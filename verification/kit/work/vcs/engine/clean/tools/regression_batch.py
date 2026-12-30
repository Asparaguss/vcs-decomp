"""Run isolated CPU regressions only after the clean pair and both audits pass."""
from pathlib import Path
import argparse,subprocess,re,sys,time,json,traceback
import io,hashlib,zipfile
from concurrent.futures import ThreadPoolExecutor
from families import WORK,OUT,verified,filehash,read,dump
from cpu_budget import Budget
from cpu_checks import RUNTIME,EXPECTED,validate
from statistics import median
import wsl_host

TOOLS=Path(__file__).parent
HARNESS=WORK/'work/vcs/headless'
BENCH=HARNESS/'bench.py'
TARGETS=('glyph-page','clump','frame-index','control')
EXTENDED=('glyph-page','motion-core','span-tree','draw-math','clump','frame-index','control')
ASSET_HASH='4b8af5f4ece7d3598192e7495bac18f624527cbc8c99a27d9f99b2b6de054866'
BENCH_HASH='b05558960e6a2024eb71bae10c6207f4cb8b53c0a0322f281d4510bd76cadbcb'
CASES_HASH='c01d0b9f518fdb4dfe63495d3187f3d7cdfb7fb0f1c590c8d829c065bc8aabdd'

def pin():
    assert filehash(TOOLS/'wsl_host.py')=='afb358d90c2d02e47be4755e0b2ecec09538154064ee0de53be4b86d8de3f6c3'
    assert filehash(RUNTIME)==EXPECTED and filehash(BENCH)==BENCH_HASH
    assert filehash(RUNTIME.parent/'assets.zip')==ASSET_HASH
    assert filehash(HARNESS/'make_cases.py')==CASES_HASH

def relative(p):return p.resolve().relative_to(WORK).as_posix()
def launch(cmd,path):
    with path.open('xb') as f:
        subprocess.run(cmd,cwd=WORK,creationflags=subprocess.CREATE_NO_WINDOW,
                       stdin=subprocess.DEVNULL,stdout=f,stderr=subprocess.STDOUT,check=True,timeout=240)
def control(n,key):
    return OUT/'headless'/f'control-{n:04d}-{key}'
def suite_dirs(n,key):
    targets=EXTENDED if n>=136 else TARGETS
    if n>=138:targets=targets[:2]+('projection',)+targets[2:]
    if n>=140:targets=targets[:1]+('display-state',)+targets[1:]
    if n>=142:targets=('ownership',)+targets
    if n>=144:targets=('lighting',)+targets
    return {k:control(n,key) if k=='control' else OUT/'headless'/f'{k}-{n:04d}-{key}' for k in targets}
def prepare(n,key,dest,log):
    def one(name):
        folder=dest[name]
        if name=='control':
            launch([sys.executable,'-B',HARNESS/'make_cases.py','--build',str(n),'--dest',folder],log/'control.log')
        else:
            body=TOOLS/(name.replace('-','_')+'_checks.py')
            launch([sys.executable,'-B',body,str(n),'--write'],log/(name+'-lift.log'))
            launch([sys.executable,'-B',TOOLS/'cpu_checks.py',str(n),name,key],log/(name+'-probe.log'))
        assert (folder/'cases.json').is_file()
    assert not any(p.exists() for p in dest.values())
    with ThreadPoolExecutor(max_workers=3) as pool:list(pool.map(one,dest))

def check(n,folder,out,w):
    spec=read(folder/'cases.json');actual=read(out)
    assert actual['passed'] and actual['workers']==w and actual['binary_sha256']==EXPECTED
    assert actual['cpu_mhz']==333 and actual['graphics']=='null' and actual['cases']==spec
    assert spec['build']==n
    if 'runtime' in spec:
        assert spec['runtime']==EXPECTED and spec['runner']==BENCH_HASH
        assert spec['audit']==filehash(OUT/'audit'/f'v2-build-{n:04d}.json')
    tests={k:t for k,t in spec['tests'].items() if k!='batch'}
    assert tests['negative']['expected'].startswith('VCS-value-')
    assert tests['smoke']['expected'].startswith('VCS-ok-')
    for k,t in tests.items():
        assert filehash(folder/(k+'.elf'))==t['sha256']
        assert t['expected'].startswith('VCS-value-' if t.get('negative',k=='negative') else 'VCS-ok-')
    expected=sorted((cpu,k,t['expected']) for cpu in ('interpreter','jit') for k,t in tests.items())
    assert sorted((c['cpu'],c['name'],c['marker']) for c in actual['checks'])==expected
    return dict(cases=filehash(folder/'cases.json'),report=filehash(out),checks=len(expected),
                seconds=actual['runner_seconds'],staging=actual['staging_seconds'])
def cached(folder,out,w,log):
    """Send only the signed-off guest inputs through a single compressed pipe."""
    t=time.perf_counter()
    meta=(folder/'cases.json').read_bytes()
    spec=json.loads(meta)
    packet=io.BytesIO()
    raw=len(meta)
    with zipfile.ZipFile(packet,'w',compression=zipfile.ZIP_DEFLATED,compresslevel=1) as z:
        z.writestr('cases.json',meta)
        for k,r in spec['tests'].items():
            assert re.fullmatch('[a-zA-Z0-9_-]+',k)
            data=(folder/(k+'.elf')).read_bytes()
            assert hashlib.sha256(data).hexdigest()==r['sha256']
            raw+=len(data)
            z.writestr(k+'.elf',data)
    elapsed=time.perf_counter()-t
    blob=packet.getvalue()
    cmd=wsl_host.command('nice','-n','8','python3','-I','-B',
         relative(TOOLS/'linux_session.py'),'batch','--workers',str(w))
    with log.open('xb') as f:
        p=subprocess.run(cmd,cwd=WORK,input=blob,stdout=subprocess.PIPE,stderr=f,
                         creationflags=subprocess.CREATE_NO_WINDOW,timeout=240)
    if p.returncode:
        if p.stdout:out.with_suffix('.partial').write_bytes(p.stdout)
        p.check_returncode()
    rec=json.loads(p.stdout)
    cache=rec['linux_cache']
    assert cache['runner']==BENCH_HASH and rec['assets_sha256']==ASSET_HASH
    assert cache['packet_sha256']==hashlib.sha256(blob).hexdigest() and cache['bytes']==len(blob)
    cache['raw']=raw
    cache['packing']=elapsed
    cache['wall']=time.perf_counter()-t
    with out.open('x',encoding='utf-8',newline='\n') as f:
        json.dump(rec,f,indent=2);f.write('\n')
    return cache

class GuestBudget(Budget):
    """Keep spare host capacity until each admitted Linux batch returns."""
    def __enter__(self):
        self.ceiling=self.jobs
        self.start_samples=[]
        return super().__enter__()
    def admit(self,busy):
        # A long guest cannot yield a slot on demand like a short compiler job.
        # Reserve capacity for the entire wave based on pre-existing host work.
        if not self.start_samples:
            self.start_samples.append(busy)
            self.ceiling=min(self.jobs,1 if busy>=38 else 2 if busy>=25 else 3 if busy>=15 else 4)
        if busy>=75:return 0
        if busy>=65:self.ceiling=max(1,min(self.ceiling,self.live-1))
        return min(self.ceiling,super().admit(busy))
    def summary(self):
        return dict(**super().summary(),guest_limit=self.ceiling)

def execute(n,dest,log,lanes,workers,timing,local=True):
    assert 1<=lanes<=len(dest) and 1<=workers<=4 and lanes*workers<=6
    pin()
    def one(name):
        with budget.slot():
            folder=dest[name]
            out=log/(name+'.json') if timing else folder/'result.json'
            assert not out.exists()
            cmd=wsl_host.command('nice','-n','8','python3',
                 relative(BENCH),relative(RUNTIME),relative(folder),relative(out),'--workers',str(workers))
            if local:
                details=cached(folder,out,workers,log/(name+'-run.log'))
            else:launch(cmd,log/(name+'-run.log'))
            observed=check(n,folder,out,workers)
            if local:observed['cache']=details
            if not timing and name!='control':validate(folder)
            return observed
    start=time.perf_counter()
    with GuestBudget(lanes,.1) as budget,ThreadPoolExecutor(max_workers=lanes) as pool:
        stats=dict(zip(dest,pool.map(one,dest),strict=True))
    elapsed=time.perf_counter()-start
    pin()
    total=sum(x['checks'] for x in stats.values())
    print(n,lanes,'x',workers,round(elapsed,3),'s',total,'checks',budget.summary()['maximum'],'% peak',flush=True)
    return dict(seconds=elapsed,suites=stats,checks=total,cpu=budget.summary(),lanes=lanes,workers=workers,linux_cache=local)
def run(n,key,benchmark=False,lanes=2,workers=2):
    assert __debug__ and re.fullmatch('[a-z0-9-]+',key)
    pin();verified(n)
    path=OUT/'iteration'/f'cpu-bench-{n:04d}-{key}' if benchmark else OUT/'headless'/f'suite-{n:04d}-{key}'
    path.mkdir(exist_ok=False,parents=True)
    start=time.perf_counter()
    record=dict(build=n,script=filehash(Path(__file__)),linux=filehash(TOOLS/'linux_session.py'),benchmark=benchmark,
                scope='Isolated linked C++ probes. Both CPU backends, null graphics, 333 MHz. No game boot or match credit.')
    try:
        if benchmark:
            assert n==130
            dest=suite_dirs(n,'r1')
            dest['control']=OUT.parent/'headless-r1/build-0130-20261227T1456059029540Z-12892/cases'
            for k,folder in dest.items():
                reference=folder/'result.json' if k!='control' else folder.parent/'result.json'
                check(n,folder,reference,read(reference)['workers'])
            modes=[(3,2,False),(1,4,True),(2,2,True),(4,1,True),(3,2,True)]
            record['runs']=[]
            for j in range(3):
                for a,b,cache in modes[j:]+modes[:j]:
                    folder=path/f'pass-{j}-{a}-{b}-{int(cache)}';folder.mkdir()
                    r=execute(n,dest,folder,a,b,True,cache)
                    if cache:assert all(s['cache']['retained'] and not s['cache']['new'] for s in r['suites'].values())
                    record['runs'].append(r)
                    dump(folder/'review.json',r)
                    if r['cpu']['maximum']>=85:raise RuntimeError('insufficient CPU margin')
            record['medians']={f'{a}x{b}-'+('linux' if cache else 'drive'):median(v['seconds'] for v in record['runs']
                 if (v['lanes'],v['workers'],v['linux_cache'])==(a,b,cache)) for a,b,cache in modes}
            print(record['medians'])
        else:
            dest=suite_dirs(n,key)
            prepare(n,key,dest,path)
            record['prepared']=time.perf_counter()-start
            record['result']=execute(n,dest,path,lanes,workers,False)
        verified(n);record['seconds']=time.perf_counter()-start
        dump(path/'report.json',record)
    except BaseException:
        (path/'failure.txt').write_text(traceback.format_exc(),encoding='utf-8')
        raise
if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('revision',type=int)
    a.add_argument('tag')
    a.add_argument('--benchmark',action='store_true')
    a.add_argument('--lanes',type=int,default=2)
    a.add_argument('--workers',type=int,default=2)
    x=a.parse_args()
    run(x.revision,x.tag,x.benchmark,x.lanes,x.workers)
