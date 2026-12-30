"""Read-only input checks and creation of fresh, private build directories."""
from pathlib import Path
import hashlib
import json
import shutil
import subprocess
import sys
import tarfile

HERE = Path(__file__).resolve().parent
REPO = HERE.parent
KIT = HERE / 'kit'
DATA = HERE / 'data'
CLEAN = Path('work/vcs/engine/clean')
TOOLS = CLEAN / 'tools'
OUT = Path('outputs/VCS-Research/clean-match-r1')
AUDIT = OUT / 'audit'
LAB = OUT.parent / 'ctw-workers-r1'
RUNTIME = OUT.parent / 'headless-r1/runtime'
MODULE = Path('outputs/VCS-PSP2000-boot-diagnostics/vcs_stock.prx')
sys.path[:0] = [str(KIT / TOOLS), str(KIT / AUDIT)]
import reference
import disc
import objects


def read(path):
    return json.loads(path.read_bytes())


def sha(path):
    return reference.filehash(path)


def save(path, data):
    with path.open('x', encoding='utf-8', newline='\n') as f:
        json.dump(data, f, sort_keys=True, indent=2)
        f.write('\n')


def check_disc(iso, module, compatible):
    pin = read(DATA / 'disc.json')
    assert pin['sha256'] == reference.PIN['disc']
    assert sha(module) == reference.PIN['prx'], 'Wrong unrelocated module'
    reference.PRX = module
    ref = reference.Reference()
    digest = sha(iso)
    strict = digest == pin['sha256']
    if strict:
        reference.disc(iso)
    elif not compatible:
        raise ValueError(f'Whole-disc SHA-256 differs ({digest}). Use --compatible-disc for a separate file check.')
    result, blobs = disc.image(iso, pin['bytes'], digest)
    for key in ('bytes', 'selected', 'overlaps', 'named_files', 'directories', 'outside_named_file_payloads'):
        assert result[key] == pin[key], f'Disc layout or content mismatch in {key}'
    assert disc.sfo(blobs[disc.SFO]) == pin['sfo']
    for path, key in [(disc.SFO, 'sfo'), (disc.UMD, 'umd'), (disc.BIN, 'eboot'), (disc.BOOT, 'boot')]:
        assert reference.sha(blobs[path]) == reference.PIN[key], path
    assert blobs[disc.UMD].startswith(b'ULUS-10160|') and not any(blobs[disc.BOOT])
    b = blobs[disc.BIN]
    assert b[:4] == b'~PSP' and reference.ztext(b, 10) == 'GTA3'
    assert [reference.word(b, n) for n in (40, 44, 48, 52)] == [
        ref.core, len(ref.raw), reference.word(ref.raw, 24), ref.byname['.rodata.sceModuleInfo'].offset]
    assert ref.raw[-336:] == b[-336:] and ref.raw[-340:] != b[-340:]
    result.update(whole_disc_exact=strict, module_sha256=sha(module), reference_sha256=pin['sha256'])
    print('Exact disc' if strict else 'Compatible only. Whole-disc SHA-256 differs.', digest, flush=True)
    print('All four disc files and the unrelocated module match.', flush=True)
    return result


def metadata():
    path = KIT / LAB / 'batch-local28/reviewed.json'
    assert sha(path) == '3d43a2a73c4a7c75b61338add28102889294225d23ca6eb6604aa11ec8b57e29'
    return read(path)


def put(source, dest, pin=None):
    if pin:
        assert sha(source) == pin, source.name
    dest.parent.mkdir(parents=True, exist_ok=True)
    with source.open('rb') as src, dest.open('xb') as dst:
        shutil.copyfileobj(src, dst)
    assert sha(dest) == (pin or sha(source))


def install(args, work, prior=False):
    old = read(KIT / OUT / 'build-0230/inputs.json')
    excluded = {KIT / OUT / 'build-0230', KIT / AUDIT / 'v2-build-0230.json'}
    def ignore(path, items):
        return [k for k in items if prior and Path(path) / k in excluded]
    shutil.copytree(KIT, work, ignore=ignore)
    for folder in ('tmp', OUT / 'iteration', OUT / 'headless', OUT.parent / 'whole-engine-r1', 'logs'):
        (work / folder).mkdir(exist_ok=True, parents=True)
    for name in ('addresses.json', 'decoder.json'):
        put(DATA / name, work / AUDIT / name)
    for name in ('PPSSPPHeadless', 'assets.zip'):
        put(HERE / 'ppsspp' / name, work / RUNTIME / name)
    put(args.module, work / MODULE, reference.PIN['prx'])
    put(args.objdiff, work / objects.CLI.relative_to(KIT), objects.PINS['objdiff'])
    put(args.zig, work / objects.ZIG.relative_to(KIT), objects.PINS['zig'])
    snc = work / objects.SNC.relative_to(KIT)
    archive = snc / 'compiler.tar.gz'
    put(args.snc, archive, objects.PINS['snc'])
    pins = old['toolchain']['binaries']
    assert len(pins) == 8
    with tarfile.open(archive, 'r:gz') as package:
        for name, pin in pins.items():
            entry = package.getmember(name)
            assert Path(name).name == name and entry.isfile()
            raw = package.extractfile(entry).read()
            assert reference.sha(raw) == pin
            with (snc / name).open('xb') as f:
                f.write(raw)
    for path in (REPO / 'src').rglob('*'):
        if not path.is_file():
            continue
        rel = path.relative_to(REPO)
        if prior and rel.as_posix() not in old['sources']:
            continue
        ordered = DATA / 'units' / path.relative_to(REPO / 'src')
        if ordered.is_file():
            assert read(ordered) == read(path)
            path = ordered
        put(path, work / CLEAN / rel)
    if not prior:
        for name, group in metadata()['groups'].items():
            cfg = DATA / 'trials' / (name + '.json')
            assert sha(cfg) == group['source']['inputs']
            for key, pin in read(cfg)['files'].items():
                put(work / CLEAN / 'src' / key, work / LAB / name / 'src' / key, pin)


def run(work, label, script, *args, isolated=False):
    cmd = [sys.executable] + (['-I'] if isolated else []) + ['-B', str(script), *map(str, args)]
    log = work / 'logs' / (label + '.txt')
    with log.open('xb') as out:
        subprocess.run(cmd, cwd=work, stdin=subprocess.DEVNULL, stdout=out, stderr=subprocess.STDOUT,
                       check=True, creationflags=subprocess.CREATE_NO_WINDOW)
    print(label, 'passed', flush=True)


def baseline(base, current):
    run(base, 'pair-0229-0230', TOOLS / 'verify_pair.py', '--first', 229, '--jobs', 3)
    proof = read(base / OUT / 'build-0230/reproduction.json')
    assert proof['files'] == 601 and not proof['mismatches']
    assert read(base / AUDIT / 'v2-build-0230.json')['rows'] == read(KIT / AUDIT / 'v2-build-0230.json')['rows']
    for group in metadata()['groups'].values():
        key = CLEAN / 'src' / group['source']['unit']
        shutil.copytree(current / key, base / key)
    run(base, 'iteration', TOOLS / 'iteration.py', 230, 'review')
    report = read(base / OUT / 'iteration/review/report.json')
    assert not report['lost'] and report['exact'] == 3228 and report['controls'] == 14
    assert set(report['added']) == set(read(KIT / LAB / 'controls-local28/stage.json')['family'])


def build(current):
    run(current, 'lift', CLEAN.parent / 'reconstructed/lift_stock.py')
    for name, group in metadata()['groups'].items():
        run(current, name, LAB / 'family_trial.py', name, group['source']['unit'], 'trial-01')
    run(current, 'pair-0231-0232', TOOLS / 'verify_pair.py', '--first', 231, '--jobs', 3)
    shutil.copytree(current / CLEAN / 'src', current / OUT / 'source-snapshots/build-0232/src')