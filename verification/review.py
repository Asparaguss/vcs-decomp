"""Recheck the independent review records and their bindings to newly compiled artifacts."""
from copy import deepcopy
from stage import AUDIT, CLEAN, FIRST, KIT, LAB, OUT, TOOLS, Path, objects, read, reference, sha, json
from fingerprint import fingerprint
import members


def digest(value):
    return reference.sha(json.dumps(value, sort_keys=True).encode())


def builds(work, base, checkpoint):
    expected = read(checkpoint.data / 'expected.json')
    assert sha(work / AUDIT / 'v2-trials.json') == expected['trials']
    pins = read(checkpoint.data / 'objects.json')
    assert len(pins) == checkpoint.objects
    old = read(work / AUDIT / f'v2-build-{checkpoint.previous:04d}.json')['rows']
    for number in checkpoint.builds:
        label = f'build-{number:04d}'
        folder = work / OUT / label
        audit = read(work / AUDIT / f'v2-{label}.json')
        assert audit['build'] == label
        assert audit['exact'] == checkpoint.exact and audit['bytes'] == checkpoint.matched
        assert {k: audit[k] for k in expected['report']} == expected['report']
        assert digest(audit['rows']) == expected['rows']
        assert all(audit['rows'][k] == v for k, v in old.items() if v[3])
        for key, pin in audit['pins'].items():
            assert sha(folder / (key + '.json')) == pin
            if key in expected['outputs']:
                assert pin == expected['outputs'][key]
        assert sha(base / OUT / 'iteration/review/functions.json') == audit['pins']['functions']
        assert sha(base / OUT / 'iteration/review/tables.json') == audit['pins']['tables']
        index = read(folder / 'objects.json')
        assert pins.keys() == index.keys()
        for key, pin in pins.items():
            raw = (folder / 'objects' / Path(key).with_suffix('.o')).read_bytes()
            assert fingerprint(objects, raw) == pin, key
    pair = read(work / OUT / f'build-{checkpoint.number:04d}/reproduction.json')
    assert pair['other'] == f'build-{checkpoint.number-1:04d}' and pair['files'] == checkpoint.stable and not pair['mismatches']


def generator(work, name, group, checkpoint):
    reviewed = work / LAB / (name + '-review') / 'guest-review.json'
    assert sha(reviewed) == group['guest_review']
    doc = read(reviewed)
    source = group['source']
    assert doc['decision'] == 'accept' and doc['credit'] == 0
    assert doc['effects_pin'] == group['effects'] and doc['generator'] == group['generator']
    assert doc['inputs'] == source['inputs'] and doc['summary'] == source['summary']
    assert doc['proof'] == source['proof_sha']
    files = doc['files'].copy()
    ports = read(checkpoint.data / 'guest-tests.json')[name]
    key, = [k for k in files if k.endswith('_inputs.py')]
    assert files[key] == ports['original']
    files[key] = ports['portable']
    # Each portable launcher differs from the reviewed one only in the SHA-256
    # of the distribution-aware regression driver. Check both identities.
    driver = TOOLS / 'regression_batch.py'
    original_pin = doc['dependencies'][driver.as_posix()].encode('ascii')
    portable_pin = sha(KIT / driver).encode('ascii')
    launcher = (KIT / LAB / name / 'guest/run_cached.py').read_bytes()
    assert launcher.count(portable_pin) == 1
    assert reference.sha(launcher.replace(portable_pin, original_pin)) == files['run_cached.py']
    files['run_cached.py'] = reference.sha(launcher)
    assert {p.name: sha(p) for p in (work / LAB / name / 'guest').glob('*.py')} == files
    for label, pin in group['pilots'].items():
        pilot = checkpoint.data / 'pilots' / name / (label + '.json')
        assert sha(pilot) == pin
        receipt = read(pilot)
        assert receipt['effects'] == group['effects'] and receipt['generator'] == group['generator']
        assert receipt['checks'] == receipt['controls'] == 68 and receipt['rows_per_base'] == group['rows']
        assert receipt['cpu_mhz'] == 333 and receipt['credit'] == 0 and receipt['retained_cache']
    return files


def check_members(checkpoint, name, unit, raw, selected):
    functions = objects.Elf(raw).functions()
    if checkpoint == FIRST:
        members.validate(name, raw)
        members.verify_helpers(name, functions, selected)
    else:
        # The five units added at 0234 have no uncredited helpers.
        assert set(functions) == selected, name
        assert fingerprint(objects, raw) == read(checkpoint.data / 'objects.json')[unit], unit


def reviewed_stage(work, checkpoint):
    meta = checkpoint.metadata()
    lab = work / LAB
    assert sha(work / OUT / f'build-{checkpoint.previous:04d}/inputs.json') == meta['baseline']
    files, evidence, decisions, family = {}, {}, {}, {}
    for name, group in meta['groups'].items():
        src = group['source']
        def pin(suffix, checksum):
            path = lab / (name + suffix)
            assert sha(path) == checksum
            evidence[name + suffix] = checksum
            return read(path)
        cfg = pin('/trial-01/inputs.json', src['inputs'])
        pin('/' + src['proof'], src['proof_sha'])
        approved = pin('-review/decisions.json', src['review_sha'])
        assert set(src['addresses'].split()) == approved.keys() == set(cfg['functions'].values())
        assert not decisions.keys() & approved.keys()
        decisions.update(approved)
        for key, checksum in cfg['files'].items():
            assert sha(work / CLEAN / 'src' / key) == checksum, key
            if key.startswith(src['unit'] + '/'):
                files[key] = checksum
        unit = src['unit'] + '/' + src['file']
        source_hash = files[unit]
        actual = set(cfg['functions'])
        generator(work, name, group, checkpoint)
        for n in ('1', '2'):
            folder = lab / name / 'trial-01' / src['profile'] / n
            assert sha(folder / 'summary.json') == src['summary']
            receipt = read(folder / 'summary.json')
            assert sha(folder / 'functions.json') == receipt['functions']
            rows = read(folder / 'functions.json')
            assert {r['name'] for r in rows} == actual
            raw = (folder / 'unit.o').read_bytes()
            check_members(checkpoint, name, unit, raw, actual)
        for n in checkpoint.builds:
            raw = (work / OUT / f'build-{n:04d}/objects' / Path(unit).with_suffix('.o')).read_bytes()
            check_members(checkpoint, name, unit, raw, actual)
        for row in rows:
            pc = row['pc']
            assert pc not in family and approved[pc]['decision'] == 'accept'
            assert approved[pc]['source_sha256'] == source_hash and row['exact']
            family[pc] = dict(text_sha=row['stock_sha256'], bytes=row['stock'],
                              compiled_sha256=row['compiled_sha256'], source_sha256=source_hash,
                              unit=unit, name=row['name'], profile=src['profile'], origin=name,
                              targets=row['targets'], relocations=row['relocations'])
    assert len(family) == len(decisions) == meta['functions'] == checkpoint.functions
    assert sum(r['bytes'] for r in family.values()) == meta['bytes'] == checkpoint.size
    assert sum(len(r['relocations']) for r in family.values()) == meta['relocations'] == checkpoint.relocations
    stage = dict(family=family, staged=files, evidence=evidence, decisions=decisions,
                 groups=list(meta['groups']), previous=checkpoint.previous, accepted={}, held={}, channel='local-families')
    path = lab / f'controls-{checkpoint.batch}/stage.json'
    assert sha(path) == checkpoint.stage
    assert stage == read(path)
    return stage


def provenance(work, group, p, label, checkpoint):
    src = group['source']
    assert p['baseline_inputs'] == group['inputs'] and p['proof'] == src['proof_sha']
    assert p['prx'] == reference.PIN['prx'] and p['roots'] == group['roots']
    if label == 'stock-01':
        assert 'candidate' not in p and p['input'] == 'relocated_stock'
        return
    c = p['candidate']
    assert c['profile'] == src['profile'] and set(c['links']) == {'08804000', '0880c000'}
    if label.startswith('trial-'):
        assert p['trial'] == int(label[-1]) and p['input'] == 'trial'
        assert c['inputs'] == src['inputs'] and c['summary'] == src['summary']
    else:
        assert label in {f'build-{n:04d}' for n in checkpoint.builds}
        assert p['input'] == 'clean' and p['build'] == int(label[-4:]) and c['trial'] == src['inputs']
        assert c['audit'] == sha(work / AUDIT / f'v2-{label}.json')
        assert c['summary'] == sha(work / OUT / label / 'summary.json')


def corruptions(work, doc, checkpoint):
    expected = reviewed_stage(work, checkpoint)
    rejected = []
    def reject(key, fn, *args):
        try:
            fn(*args)
        except (ValueError, KeyError, AssertionError):
            rejected.append(key)
            return
        raise AssertionError('Unexpected acceptance ' + key)
    def frozen(candidate):
        assert candidate == expected
    def layout(candidate):
        for path in candidate['staged']:
            dest = work / CLEAN / 'src'
            assert (dest / path).resolve().is_relative_to(dest)
    frozen(doc)
    layout(doc)
    for k in ('previous', 'groups', 'accepted', 'held', 'decisions', 'channel', 'staged', 'evidence'):
        reject(k, frozen, dict(doc, **{k: ['scene'] if k == 'groups' else {'unexpected': 1}}))
    for pc, row in doc['family'].items():
        for key in ('profile', 'name', 'source_sha256', 'unit', 'bytes', 'origin', 'relocations',
                    'targets', 'compiled_sha256', 'text_sha'):
            changed = deepcopy(doc)
            changed['family'][pc][key] = 'changed' if key != 'relocations' else (
                row[key][:-1] if row[key] else [[0, 4, 'invented']])
            reject(pc + '-' + key, frozen, changed)
        for key in ('decision', 'ownership', 'aliasing', 'types', 'abi'):
            changed = deepcopy(doc)
            changed['decisions'][pc][key] = 'hold'
            reject(pc + '-' + key, frozen, changed)
    reject('escape', layout, dict(doc, staged={**doc['staged'], '../elsewhere': '0'}))
    for name, group in checkpoint.metadata()['groups'].items():
        root = work / LAB / name
        p = read(root / 'guest/cached-trial-01/cases/cases.json')['provenance']
        provenance(work, group, p, 'trial-01', checkpoint)
        reject(name + '-stock', provenance, work, group, p, 'stock-01', checkpoint)
        reject(name + '-trial', provenance, work, group, p, 'trial-02', checkpoint)
        bad = dict(p, candidate=dict(p['candidate'], profile='wrong'))
        reject(name + '-profile', provenance, work, group, bad, 'trial-01', checkpoint)
        raw = (root / 'trial-01' / group['source']['profile'] / '1/unit.o').read_bytes()
        selected = {v['name'] for v in doc['family'].values() if v['origin'] == name}
        if checkpoint == FIRST:
            members.member_tests(name, raw, selected, reject)
        else:
            assert set(objects.Elf(raw).functions()) == selected
    assert len(set(rejected)) == len(rejected) == checkpoint.rejections
    assert sorted(rejected) == sorted(read(checkpoint.data / 'rejections.json'))
    return rejected
