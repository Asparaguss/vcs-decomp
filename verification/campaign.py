"""Replay each challenge with both CPU backends. Verify the resulting ELFs and logs."""
from concurrent.futures import ThreadPoolExecutor
from contextlib import contextmanager
import re
from stage import AUDIT, DATA, LAB, OUT, TOOLS, metadata, read, reference, run, save, sha, json, subprocess
from review import corruptions, digest, generator, provenance, reviewed_stage


@contextmanager
def session(work):
    cmd = ['wsl.exe', '-d', 'kali-linux', '--exec', 'python3', '-I', '-B', (TOOLS / 'linux_session.py').as_posix()]
    with subprocess.Popen([*cmd, 'hold'], cwd=work, stdout=subprocess.PIPE,
                          stdin=subprocess.DEVNULL, creationflags=subprocess.CREATE_NO_WINDOW) as holder:
        line = holder.stdout.readline()
        if not line:
            raise RuntimeError('No WSL session acquired. Check the distro and any existing test session.')
        try:
            status = json.loads(line)
            assert status['running'] and holder.poll() is None
            yield
        finally:
            if holder.poll() is None:
                subprocess.run([*cmd, 'stop'], cwd=work, check=True, creationflags=subprocess.CREATE_NO_WINDOW)
            assert holder.wait(timeout=30) == 0


def check_images(folder, tests, historical):
    # The fresh result token includes this build's provenance. Compare the entire
    # guest with its historical digest after substituting just that token in RAM.
    # The on-disk guest and the result checked by verify.py stay unchanged.
    assert tests.keys() == historical.keys()
    for key, test in tests.items():
        marker, pin = historical[key]
        body = (folder / 'cases' / (key + '.elf')).read_bytes()
        assert reference.sha(body) == test['sha256']
        actual = test['expected']
        assert re.fullmatch(r'VCS-[a-z_0-9]+-[0-9a-f]{8}-[0-9a-f]{14}-[0-9]+', actual)
        assert actual.split('-')[:3] == marker.split('-')[:3] and actual.split('-')[-1] == marker.split('-')[-1]
        assert body.count(actual.encode()) == 1
        # The same token also labels each failure path (clock, trace, individual calls).
        suffix = ('-' + actual.split('-', 2)[2] + '\n').encode()
        prior = ('-' + marker.split('-', 2)[2] + '\n').encode()
        pattern = rb'VCS-[a-zA-Z0-9_]+' + re.escape(suffix)
        assert len(re.findall(pattern, body)) == body.count(suffix) > 0
        assert reference.sha(body.replace(suffix, prior)) == pin, key


def campaign(work, name, label, replay=True):
    group = metadata()['groups'][name]
    root = LAB / name / 'guest'
    folder = work / root / ('cached-' + label)
    if label == 'stock-01':
        args = ['--stock']
    elif label.startswith('trial-'):
        args = ['--trial', int(label[-1])]
    else:
        args = ['--build', int(label[-4:]), '--sha', sha(work / OUT / label / 'summary.json')]
    tag = name + '-' + label
    if replay:
        run(work, tag, root / 'run_cached.py', label, *args, '--workers', 2, isolated=True)
        run(work, tag + '-verify', root / 'verify.py', *args, '--result', folder / 'result.json', isolated=True)
    doc = read(folder / 'cases/cases.json')
    receipt = read(folder / 'success.json')
    assert receipt['manifest'] == sha(folder / 'cases/cases.json')
    assert receipt['result_sha256'] == sha(folder / 'result.json')
    assert receipt['checks'] == receipt['controls'] == 68 and receipt['cpu_mhz'] == 333
    assert receipt['retained_cache'] and receipt['workers'] == 2 and receipt['credit'] == 0
    assert receipt['effects'] == group['effects'] and receipt['rows_per_base'] == group['rows']
    assert doc['generator'] == generator(work, name, group)
    provenance(work, group, doc['provenance'], label)
    tests = doc['tests']
    assert len(tests) == 34
    for base in ('08804000', '0880c000'):
        kinds = sorted(test['kind'] for test in tests.values() if test['base'] == base)
        assert kinds == sorted(group['kinds'])
    shape = {k: {field: v for field, v in t.items() if field not in ('sha256', 'expected')}
             for k, t in tests.items()}
    assert digest(shape) == read(DATA / 'guest-tests.json')[name]['tests']
    check_images(folder, tests, read(DATA / 'guest-images.json')[name][label])
    return receipt


def guests(work):
    stage = reviewed_stage(work)
    groups = metadata()['groups']
    assert len(groups) == 6 and sum(g['rows'] for g in groups.values()) == 435
    result = {}
    with session(work), ThreadPoolExecutor(3) as pool:
        for label in ('stock-01', 'trial-01', 'trial-02', 'build-0231', 'build-0232'):
            jobs = {k: pool.submit(campaign, work, k, label) for k in groups}
            result[label] = {k: job.result() for k, job in jobs.items()}
            if label == 'trial-02':
                save(work / 'rejections.json', corruptions(work, stage))
    assert sum(v['checks'] for k, g in result.items() if k.startswith('build') for v in g.values()) == 816
    assert sum(v['checks'] for k, g in result.items() if not k.startswith('build') for v in g.values()) == 1224
    save(work / 'guest-receipts.json', result)


def controls(work):
    pins = read(DATA / 'replay-controls.json')
    original = read(DATA / 'controls.json')
    def execute(key):
        name, kind = key.split('-')
        if kind == 'primary':
            script = TOOLS / (name + ('_checks.py' if name == 'flow' else '_controls.py'))
            output = OUT / 'iteration' / f'{name}-primary-build-0232.json'
        else:
            script = AUDIT / (name + '_controls.py')
            output = AUDIT / f'{name}-controls-build-0232.json'
        run(work, key, script, 'build-0232', '--write')
        assert sha(work / output) == pins[key]
        doc = read(work / output)
        count = doc.get('total', doc.get('rejected', doc.get('rejections')))
        assert count == original[key]['rejected'], (key, type(count))
        return count
    with ThreadPoolExecutor(3) as pool:
        counts = dict(zip(pins, pool.map(execute, pins)))
    assert len(counts) == 6
    save(work / 'controls.json', counts)


def regression(work):
    run(work, 'regression', TOOLS / 'regression_batch.py', 232, 'public', '--lanes', 2, '--workers', 2)
    result = read(work / OUT / 'headless/suite-0232-public/report.json')['result']
    assert result['checks'] == 140 and len(result['suites']) == 11
    assert sum(s['checks'] for s in result['suites'].values()) == 140
    assert {k: v['checks'] for k, v in result['suites'].items()} == read(DATA / 'suites.json')