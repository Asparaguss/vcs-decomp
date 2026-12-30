"""Read-only input checks and creation of fresh, private build directories."""
from dataclasses import dataclass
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


@dataclass(frozen=True)
class Checkpoint:
    number: int
    batch: str
    registry: str
    stage: str
    functions: int
    size: int
    relocations: int
    exact: int
    matched: int
    objects: int
    stable: int
    groups: int
    cases: int
    rejections: int

    @property
    def data(self):
        return DATA if self.number == 232 else DATA / f'{self.number:04d}'

    @property
    def builds(self):
        return (self.number - 1, self.number)

    @property
    def previous(self):
        return self.number - 2

    def metadata(self):
        path = KIT / LAB / f'batch-{self.batch}/reviewed.json'
        assert sha(path) == self.registry
        meta = read(path)
        assert meta['label'] == self.batch and meta['previous'] == self.previous
        return meta


FIRST = Checkpoint(232, 'local28',
                   '3d43a2a73c4a7c75b61338add28102889294225d23ca6eb6604aa11ec8b57e29',
                   '8f9fd0b4c9e56e6ebf630a324891ba824915f10519b072751c9b1c4acbb23025',
                   57, 11748, 559, 3228, 479276, 590, 607, 6, 435, 3557)
LATEST = Checkpoint(234, 'local29',
                    '41e9dda151916228de634ddef60a24ad0b651087879b88c23da4da2075b67131',
                    '1daac5b535c3114623a7b45deff9098728ab0fc5171487fa4763c6b5f61761d8',
                    23, 2120, 47, 3251, 481396, 595, 612, 5, 173, 369)


def put(source, dest, pin=None):
    if pin:
        assert sha(source) == pin, source.name
    dest.parent.mkdir(parents=True, exist_ok=True)
    with source.open('rb') as src, dest.open('xb') as dst:
        shutil.copyfileobj(src, dst)
    assert sha(dest) == (pin or sha(source))


def install(args, work, checkpoint=None):
    prior = checkpoint is None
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
    # Only the historical evidence used by the guest readers goes in the new
    # workspace. The actual preceding build is reproduced separately.
    previous = LATEST.data / 'baseline'
    if checkpoint == LATEST:
        for name in ('inputs.json', 'symbols.json', 'summary.json'):
            put(previous / name, work / OUT / 'build-0232' / name)
        put(previous / 'v2-build-0232.json', work / AUDIT / 'v2-build-0232.json')
    sources = old['sources'] if prior else read(previous / 'inputs.json')['sources']
    for path in (REPO / 'src').rglob('*'):
        if not path.is_file():
            continue
        rel = path.relative_to(REPO)
        if checkpoint != LATEST and rel.as_posix() not in sources:
            continue
        ordered = DATA / 'units' / path.relative_to(REPO / 'src')
        if ordered.is_file():
            assert read(ordered) == read(path)
            path = ordered
        put(path, work / CLEAN / rel)
    if not prior:
        for name, group in checkpoint.metadata()['groups'].items():
            cfg = checkpoint.data / 'trials' / (name + '.json')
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


def baseline(base, current, checkpoint):
    if checkpoint == FIRST:
        run(base, 'pair-0229-0230', TOOLS / 'verify_pair.py', '--first', 229, '--jobs', 3)
        proof = read(base / OUT / 'build-0230/reproduction.json')
        assert proof['files'] == 601 and not proof['mismatches']
    number = checkpoint.previous
    audit = AUDIT / f'v2-build-{number:04d}.json'
    assert read(base / audit)['rows'] == read(current / audit)['rows']
    for group in checkpoint.metadata()['groups'].values():
        key = CLEAN / 'src' / group['source']['unit']
        shutil.copytree(current / key, base / key)
    run(base, 'iteration', TOOLS / 'iteration.py', number, 'review')
    report = read(base / OUT / 'iteration/review/report.json')
    assert not report['lost'] and report['exact'] == checkpoint.exact and report['controls'] == 14
    stage = KIT / LAB / f'controls-{checkpoint.batch}/stage.json'
    assert sha(stage) == checkpoint.stage
    assert set(report['added']) == set(read(stage)['family'])


def build(current, checkpoint):
    run(current, 'lift', CLEAN.parent / 'reconstructed/lift_stock.py')
    for name, group in checkpoint.metadata()['groups'].items():
        run(current, name, LAB / 'family_trial.py', name, group['source']['unit'], 'trial-01')
    first, last = checkpoint.builds
    run(current, f'pair-{first:04d}-{last:04d}', TOOLS / 'verify_pair.py', '--first', first, '--jobs', 3)
    shutil.copytree(current / CLEAN / 'src', current / OUT / f'source-snapshots/build-{last:04d}/src')
