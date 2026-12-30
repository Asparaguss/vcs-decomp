"""Run PPSSPPHeadless inside WSL. Each child has its own disposable home and Memory Stick."""
import argparse, concurrent.futures, hashlib, json, os, re, shutil, statistics
import io, subprocess, tempfile, time, zipfile
from pathlib import Path
if not __debug__:raise RuntimeError('Assertions required')
def digest(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def main():
    started=time.perf_counter()
    parser=argparse.ArgumentParser()
    parser.add_argument('binary',type=Path)
    parser.add_argument('cases',type=Path)
    parser.add_argument('report',type=Path)
    parser.add_argument('--benchmark',action='store_true')
    parser.add_argument('--workers',type=int,choices=(1,2,3,4),default=1)
    args=parser.parse_args()
    binary=args.binary.resolve(strict=True)
    spec=json.loads((args.cases/'cases.json').read_text())
    details={'binary_sha256':digest(binary),'cases':spec,'cpu_mhz':333,'graphics':'null','checks':[],'runs':[]}
    if args.report.exists():raise FileExistsError(args.report)
    def save():
        details['runner_seconds']=time.perf_counter()-started
        args.report.write_text(json.dumps(details,indent=2)+'\n')
    with tempfile.TemporaryDirectory(prefix='vcs-headless-') as tmp:
        base=Path(tmp)
        # Keep DrvFS and process launch across the Windows/WSL boundary out of the timings.
        exe=base/'PPSSPPHeadless'
        shutil.copyfile(binary,exe);exe.chmod(0o700)
        assert digest(exe)==details['binary_sha256']
        # A single read avoids hundreds of metadata round trips over WSL's
        # Windows filesystem bridge. Only the local, pinned bundle is accepted.
        bundle=binary.parent/'assets.zip'
        if bundle.exists():
            contents=bundle.read_bytes()
            details['assets_sha256']=hashlib.sha256(contents).hexdigest()
            assert details['assets_sha256']=='4b8af5f4ece7d3598192e7495bac18f624527cbc8c99a27d9f99b2b6de054866'
            with zipfile.ZipFile(io.BytesIO(contents)) as z:z.extractall(base/'assets')
            del contents
        elif (binary.parent/'assets').is_dir():
            shutil.copytree(binary.parent/'assets',base/'assets')
        homes=[]
        fixtures={}
        for name,test in spec['tests'].items():
            if spec.get('reference_only'):
                assert re.fullmatch(r'matrix-[a-z0-9-]+',name)
            else:assert name in ('smoke','negative','batch') or re.fullmatch(r'family-[a-zA-Z0-9_]+',name)
            fixtures[name]=(args.cases/(name+'.elf')).read_bytes()
            assert hashlib.sha256(fixtures[name]).hexdigest()==test['sha256']
        for i in range(4 if args.benchmark else args.workers):
            home=base/f'worker{i}'
            home.mkdir();homes.append(home)
            for d in ('memstick','config','cache','tmp','data'):(home/d).mkdir()
            for name,test in spec['tests'].items():
                dst=home/(name+'.elf')
                dst.write_bytes(fixtures[name])
                assert digest(dst)==test['sha256']
        details['staging_seconds']=time.perf_counter()-started
        def run(worker,name,cpu):
            home=homes[worker]
            env=dict(os.environ,HOME=str(home),XDG_CONFIG_HOME=str(home/'config'),
                     XDG_CACHE_HOME=str(home/'cache'),XDG_DATA_HOME=str(home/'data'),
                     TMPDIR=str(home/'tmp'))
            cmd=[str(exe),'--graphics=null','--cpu='+cpu,'--cpu-mhz=333',
                 '--memstick='+str(home/'memstick'),'--timeout=30','--timeout-wall=45',str(home/(name+'.elf'))]
            start=time.perf_counter()
            p=subprocess.run(cmd,cwd=home,env=env,stdin=subprocess.DEVNULL,
                             capture_output=True,timeout=60)
            elapsed=time.perf_counter()-start
            out=p.stdout.decode(errors='replace').strip()
            err=p.stderr.decode(errors='replace').strip()
            markers=re.findall(r'VCS-[\w-]+',out)
            if p.returncode or markers!=[spec['tests'][name]['expected']] or 'TIMEOUT' in out+err:
                raise RuntimeError((worker,name,cpu,p.returncode,out[-800:],err[-800:]))
            return dict(name=name,cpu=cpu,worker=worker,seconds=round(elapsed,6),marker=markers[0],stderr=err[-240:])
        try:
            if not args.benchmark:
                names=[n for n in spec['tests'] if n!='batch']
                if spec.get('reference_only'):
                    assert 'matrix-grid' in names
                else:
                    assert 'negative' in names and 'smoke' in names
                # Each lane owns its own home, memory stick and sequential jobs.
                tasks=[(name,cpu) for cpu in ['interpreter','jit'] for name in names]
                def verify_lane(i):
                    return [run(i,name,cpu) for name,cpu in tasks[i::args.workers]]
                details['workers']=args.workers
                with concurrent.futures.ThreadPoolExecutor(args.workers) as pool:
                    for lane_results in pool.map(verify_lane,range(args.workers)):
                        for result in lane_results:
                            details['checks'].append(result)
                            print(result['cpu'],result['name'],result['marker'],flush=True)
                assert len(details['checks'])==len(tasks)
                details['passed']=True
                return
            assert not spec.get('reference_only')
            # The intentionally wrong answer must be caught by the same guest comparison.
            for cpu in ['interpreter','jit']:
                for name in ['smoke','negative','batch']:
                    result=run(0,name,cpu)
                    details['checks'].append(result)
                    print(cpu,name,result['marker'],result['seconds'],flush=True)
            count=sum(spec['cases'].values())*spec['tests']['batch']['loops']
            jobs=12
            def lane(i,tasks):
                return [run(i,'batch','jit')['seconds'] for _ in range(tasks)]
            schedule=[(1,2,3,4),(4,3,2,1),(2,4,1,3),(3,1,4,2)]
            for r,order in enumerate(schedule):
                for w in order:
                    start=time.perf_counter()
                    with concurrent.futures.ThreadPoolExecutor(w) as pool:
                        futures=[pool.submit(lane,i,jobs//w) for i in range(w)]
                        times=[t for f in futures for t in f.result()]
                    seconds=time.perf_counter()-start
                    assert len(times)==jobs
                    details['runs'].append(dict(round=r+1,workers=w,jobs=jobs,seconds=seconds,
                        calls=jobs*count,child_seconds=times))
                    print(r+1,w,round(seconds,3),flush=True)
                    save()
            medians={w:statistics.median(v['seconds'] for v in details['runs'] if v['workers']==w) for w in schedule[0]}
            details['median_seconds']=medians
            if args.benchmark:
                details['speedup']={w:medians[1]/v for w,v in medians.items()}
                # Prefer the smallest pool within 10 percent of the fastest elapsed time.
                details['recommended']=min(w for w,v in medians.items() if v<=1.1*min(medians.values()))
                print(medians,details['recommended'])
            details['passed']=True
        except Exception as e:
            details.update(passed=False,error=repr(e));raise
        finally:save()
if __name__=='__main__':main()
