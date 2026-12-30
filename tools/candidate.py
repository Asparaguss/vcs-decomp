"""Compare candidate C++ with the US 1.03 module. Never assigns checkpoint credit."""
import argparse
from collections import defaultdict
import hashlib
import json
from pathlib import Path
import shutil
import struct
import subprocess
import sys
import tarfile

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
VERIFY = ROOT / 'verification'
TOOLS = Path('work/vcs/engine/clean/tools')
BASES = (0x08804000, 0x0880c000)
sys.path.insert(0, str(HERE))

from check import require, sha


def read(path):
    return json.loads(path.read_bytes())


def save(path, data):
    with path.open('x', encoding='utf-8', newline='\n') as stream:
        json.dump(data, stream, indent=2, sort_keys=True)
        stream.write('\n')


def digest(path):
    with path.open('rb') as stream:
        return hashlib.file_digest(stream, 'sha256').hexdigest()


def copy_verified(src, dest, pin):
    require(src.is_file() and digest(src) == pin, f'Unexpected input {src.name}')
    dest.parent.mkdir(parents=True, exist_ok=True)
    with src.open('rb') as stream, dest.open('xb') as target:
        shutil.copyfileobj(stream, target)
    require(digest(dest) == pin, f'Changed input {src.name}')


def setup(args, work):
    """The existing verifier resolves its tools relative to its own directory."""
    pins = read(VERIFY / 'manifest.json')
    prefix = 'kit/' + TOOLS.as_posix() + '/'
    for key, pin in pins.items():
        if key.startswith(prefix) and key.endswith('.py'):
            dest = work / key.removeprefix('kit/')
            require(dest.resolve().is_relative_to(work / TOOLS), 'Invalid kit path')
            copy_verified(VERIFY / key, dest, pin)
    sys.path.insert(0, str(work / TOOLS))
    import objects
    import reference
    import linkage
    import workshop

    require(objects.WORK == linkage.WORK == workshop.WORK == work, 'Wrong verification directory')
    require(digest(args.reference) == reference.PIN['prx'], 'Expected the unrelocated US 1.03 module')
    reference.PRX = args.reference
    ref = reference.Reference()
    if not args.objects:
        # Use the same archive, eight tool binaries and two host executables as run.py.
        key = 'data/0234/baseline/inputs.json'
        require(digest(VERIFY / key) == pins[key], 'Changed tool inventory')
        tools = read(VERIFY / key)['toolchain']
        archive = objects.SNC / 'compiler.tar.gz'
        copy_verified(args.snc, archive, objects.PINS['snc'])
        copy_verified(args.zig, objects.ZIG, objects.PINS['zig'])
        copy_verified(args.objdiff, objects.CLI, objects.PINS['objdiff'])
        require(len(tools['binaries']) == 8, 'Incomplete tool inventory')
        with tarfile.open(archive, 'r:gz') as package:
            for name, pin in tools['binaries'].items():
                member = package.getmember(name)
                require(Path(name).name == name and member.isfile(), 'Invalid archive entry')
                raw = package.extractfile(member).read()
                require(sha(raw) == pin, f'Wrong compiler component {name}')
                with (objects.SNC / name).open('xb') as output:
                    output.write(raw)
        require(objects.check_tools() == tools, 'Unexpected toolchain')
    return ref, objects, linkage, workshop


def targets(row):
    """Only explicit names may supply addresses. Never fill gaps from stock bytes."""
    symbols = {row['symbol']: int(row['address'], 16)}
    for name, value in row['bindings'].items():
        if value is not None:
            address = int(value, 16)
            require(symbols.setdefault(name, address) == address, f'Inconsistent binding {name}')
    return symbols


def inspect_body(o, ref, row, fn):
    """Check one function at the independently established extent."""
    pc = int(row['address'], 16)
    record = dict(pc=pc, linear=True, section='.text', bytes=row['size'])
    symbols = targets(row)
    sites = [{'offset': off, 'type': kind, 'symbol': name} for off, kind, name in fn.relocs]
    result = dict(compiled_bytes=len(fn.body), relocations=sites)
    if len(fn.body) != row['size']:
        return dict(result, status='MISMATCH', reason=f"Expected {row['size']} bytes, got {len(fn.body)}")
    referenced = {name for _, _, name in fn.relocs}
    unresolved = (referenced - symbols.keys()) | {k for k, v in row['bindings'].items() if v is None}
    if unresolved:
        return dict(result, status='INCOMPLETE', reason='Unresolved symbols: ' + ', '.join(sorted(unresolved)))
    unused = row['bindings'].keys() - referenced
    if unused:
        return dict(result, status='INCOMPLETE', reason='Unused bindings: ' + ', '.join(sorted(unused)))
    comparison = o.compare(ref, record, fn, symbols)
    result['comparison'] = comparison
    if not comparison['exact']:
        why = comparison['reason']
        if 'first_difference' in comparison:
            why += f" at byte +0x{comparison['first_difference']:x}"
        return dict(result, status='MISMATCH', reason=why)
    # A successful bind must account for every reference fixup and ordered
    # relocation, including signed GP offsets consumed by the linker.
    for base in BASES:
        o.bind(ref, pc, fn, symbols, base)
    return dict(result, status='OBJECT_MATCH')


def inspect_pair(o, ref, rows, raw):
    """Preserve both objects and compare the two emissions independently."""
    require(len(raw) == 2, 'Two SNC objects required')
    tables = []
    for data in raw:
        require(o.word(data, 36) == 0x10a23001, 'Unexpected SNC object flags')
        tables.append(o.Elf(data).functions())
    require(o.canonical_debug_copy(raw[0]) == o.canonical_debug_copy(raw[1]),
            'Repeated objects differ after timestamp normalization')
    declared = {r['symbol'] for r in rows}
    for table in tables:
        require(declared == table.keys(),
                f'Emitted symbols differ. Missing {sorted(declared - table.keys())}, '
                f'undeclared {sorted(table.keys() - declared)}')
    grades = [[inspect_body(o, ref, row, table[row['symbol']]) for row in rows] for table in tables]
    require(grades[0] == grades[1], 'Repeated comparisons disagree')
    return grades[0], tables


def link_pair(ref, linkage, rows, tables, dest):
    """As in family_trial.py, require two complete links and objdiff per emission."""
    symbols = {}
    for row in rows:
        for name, address in targets(row).items():
            require(symbols.setdefault(name, address) == address, f'Inconsistent binding {name}')
    results = []
    for number, table in enumerate(tables, 1):
        folder = dest / str(number)
        hits = {int(row['address'], 16): table[row['symbol']] for row in rows}
        require(len(hits) == len(rows) == len(table), 'Incomplete function set')
        links = [linkage.link(ref, hits, symbols, folder / f'link-{base:08x}', base) for base in BASES]
        diff = linkage.objdiff_exact(ref, hits, symbols, folder / 'objdiff')
        require(diff['normalized_exact'] == len(hits), 'Incomplete objdiff')
        summary = dict(links=links, objdiff=diff, credit=0)
        save(folder / 'links.json', summary)
        results.append(summary)
    require(len(results) == 2 and results[0] == results[1], 'Link or objdiff evidence differs')
    return results[0]


def eligibility(row, bounds):
    if bounds.get(int(row['address'], 16)) != row['size']:
        return 'Independent function boundary required'
    if row['assembly'] != 'none':
        return 'Assembly or compiler barrier requires separate review'
    return ''


def check_unit(args, kit, rows, bounds, folder, source):
    ref, o, linkage, workshop = kit
    blocked = [eligibility(r, bounds) for r in rows]
    if any(blocked):
        return [dict(status='INCOMPLETE', reason=why or 'Another function in this source needs review')
                for why in blocked]
    profile = rows[0]['profile']
    require(all(row['profile'] == profile for row in rows), 'One profile required per source')
    require(o.PROFILES[profile] == read(ROOT / 'config/profiles.json')[profile], 'Compiler flags differ')
    raw = []
    for i in (1, 2):
        dest = folder / str(i)
        dest.mkdir()
        if args.objects:
            blob, diagnostic = args.objects[i - 1].read_bytes(), b''
        else:
            blob, diagnostic = workshop.compile_profile(source, profile)
        (dest / 'unit.o').write_bytes(blob)
        if diagnostic:
            (dest / 'diagnostic.txt').write_bytes(diagnostic)
            raise ValueError(f'SNC diagnostic in trial {i}. See diagnostic.txt')
        raw.append(blob)
    grades, tables = inspect_pair(o, ref, rows, raw)
    save(folder / 'comparisons.json', grades)
    if args.objects or any(g['status'] != 'OBJECT_MATCH' for g in grades):
        for grade in grades:
            if grade['status'] == 'OBJECT_MATCH':
                grade['reason'] = ('Supplied objects only. Compiler provenance, both links and objdiff unverified'
                                   if args.objects else 'Link skipped because another member needs work')
        return grades
    link_pair(ref, linkage, rows, tables, folder)
    for grade in grades:
        grade['status'] = 'LINKED_MATCH'
    return grades


def exit_code(results):
    states = {v['status'] for v in results}
    if 'MISMATCH' in states:
        return 1
    return 0 if states == {'LINKED_MATCH'} else 2


def run(args, rows, included, bounds, manifest_pin):
    work = args.work.resolve()
    require(not work.is_relative_to(ROOT) and not work.exists(), 'Choose a new --work directory outside the checkout')
    units = defaultdict(list)
    for r in rows:
        units[r['source']].append(r)
    if args.objects:
        require(len(units) == 1, 'Supply a pair of objects for one source at a time')
        require(not args.objects[0].samefile(args.objects[1]), 'Supply two distinct object files')
    work.mkdir(parents=True)
    (work / 'tmp').mkdir()
    (work / 'units').mkdir()
    source_pins = {}
    published = read(ROOT / 'config/sources.json')
    for path in sorted(included):
        key = path.relative_to(ROOT).as_posix()
        source_pins[key] = digest(path)
        if key.startswith('src/'):
            require(published.get(key) == source_pins[key], f'Changed checkpoint dependency {key}')
        copy_verified(path, work / 'input' / key, source_pins[key])
    kit = setup(args, work)
    report = dict(credit=0, manifest=manifest_pin, sources=source_pins, reference=kit[1].PIN['prx'],
                  mode='objects' if args.objects else 'native', results=[])
    if not args.objects:
        report['toolchain'] = kit[1].check_tools()
    for i, (name, batch) in enumerate(units.items(), 1):
        folder = work / 'units' / f'{i:04d}'
        folder.mkdir()
        try:
            grades = check_unit(args, kit, batch, bounds, folder, work / 'input' / name)
        except (AssertionError, KeyError, ValueError, OSError, RuntimeError, subprocess.SubprocessError,
                IndexError, struct.error) as error:
            (folder / 'error.txt').write_text(repr(error), encoding='utf-8')
            grades = [dict(status='INCOMPLETE', reason=f'{type(error).__name__}: {str(error)[:350]}')
                      for _ in batch]
        for row, grade in zip(batch, grades, strict=True):
            result = dict(address=row['address'], symbol=row['symbol'], source=name, profile=row['profile'],
                          evidence=folder.relative_to(work).as_posix(), **grade)
            report['results'].append(result)
    for name, pin in source_pins.items():
        require(digest(ROOT / name) == digest(work / 'input' / name) == pin, f'Changed input {name}')
    require(digest(args.manifest) == report['manifest'], 'Manifest changed')
    require(digest(args.reference) == report['reference'], 'Reference changed')
    if not args.objects:
        require(kit[1].check_tools() == report['toolchain'], 'Toolchain changed')
    save(work / 'summary.json', report)
    for result in report['results']:
        print(result['address'], result['symbol'], result['status'], result.get('reason', ''))
    print('No checkpoint credit. Local evidence:', work / 'summary.json')
    return exit_code(report['results'])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--manifest', required=True, type=Path)
    parser.add_argument('--example', action='store_true', help='Check only the published queue pair example')
    parser.add_argument('--lint', action='store_true', help='Check metadata and source declarations only')
    parser.add_argument('--reference', type=Path, help='Local US 1.03 unrelocated module')
    parser.add_argument('--work', type=Path, help='New private directory outside the checkout')
    parser.add_argument('--objects', nargs=2, type=Path, metavar=('FIRST', 'SECOND'),
                        help='Compare two existing SNC objects for one source. No compiler or linked result.')
    for tool in ('snc', 'objdiff', 'zig'):
        parser.add_argument('--' + tool, type=Path, help='Same pinned file as verification/run.py')
    args = parser.parse_args()
    if not __debug__ or not sys.flags.isolated or not sys.dont_write_bytecode:
        parser.error('Use python -I -B tools/candidate.py with assertions enabled')
    if sys.version_info < (3, 11):
        parser.error('Use Python 3.11 or newer')
    from candidate_manifest import validate, boundaries
    manifest_pin = digest(args.manifest)
    included = set()
    rows = validate(ROOT, [args.manifest.absolute()], example=args.example, included=included)
    require(digest(args.manifest) == manifest_pin, 'Manifest changed during validation')
    bounds = boundaries(ROOT)
    tools = (args.snc, args.objdiff, args.zig)
    if args.lint:
        if any(tools) or args.objects or args.reference or args.work:
            parser.error('--lint accepts no local tool or game inputs')
        for r in rows:
            issue = eligibility(r, bounds)
            unknown = sorted(k for k, v in r['bindings'].items() if v is None)
            print(r['address'], r['symbol'], 'LINT_OK', issue,
                  'Unresolved: ' + ', '.join(unknown) if unknown else '')
        print('Metadata only. No compiler, link or runtime verification.')
        return 0
    if not args.reference or not args.work:
        parser.error('Supply --reference and --work, or use --lint')
    if args.objects:
        if any(tools):
            parser.error('Choose either --objects or the full native toolchain')
    elif not all(tools) or sys.platform != 'win32':
        parser.error('Native checks require Windows with --snc, --objdiff and --zig')
    return run(args, rows, included, bounds, manifest_pin)


if __name__ == '__main__':
    try:
        sys.exit(main())
    except (ValueError, KeyError, OSError, AssertionError, tarfile.TarError) as exc:
        print(f'INCOMPLETE  {exc or type(exc).__name__}', file=sys.stderr)
        sys.exit(2)
