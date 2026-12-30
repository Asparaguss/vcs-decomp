"""Coordinate two uncached SNC builds and their independent audits.

Usage: python -B verify_pair.py --first N --publish
Use --benchmark 128 --tag NAME --jobs 7 to time the frozen source without publication.
The two compilations never overlap. A failed stage leaves all evidence in place.
"""
from pathlib import Path
from concurrent.futures import ThreadPoolExecutor
import argparse,hashlib,json,sys,subprocess,re,time,os,traceback

TOOLS=Path(__file__).resolve().parent
PROJECT=TOOLS.parent
WORK=PROJECT.parents[3]
OUT=WORK/'outputs/VCS-Research/clean-match-r1'
AUDIT=OUT/'audit'
SELF=Path(__file__).resolve()

def read(p):return json.loads(p.read_bytes())
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def save(p,x):
    with p.open('x',encoding='utf-8',newline='\n') as f:json.dump(x,f,indent=2,sort_keys=True);f.write('\n')
def guard(c,msg):
    if not c:raise RuntimeError(msg)
def checksums():
    # Keep both the primary scripts and the separate verifier fixed during a pair.
    return {p.relative_to(WORK).as_posix():sha(p) for root in (TOOLS,AUDIT) for p in sorted(root.glob('*.py'))}

def frozen_sources(n):
    base=OUT/f'build-{n:04d}'
    proof=read(AUDIT/('v2-'+base.name+'.json'))
    for k,h in proof['pins'].items():guard(sha(base/(k+'.json'))==h,'baseline record changed')
    expected=read(base/'inputs.json')['sources']
    current={x.relative_to(PROJECT).as_posix():sha(x) for x in (PROJECT/'src').rglob('*')
             if x.is_file() and x.suffix in ('.hpp','.cpp','.h','.c','.py','.json')}
    guard(current=={p:h for p,h in expected.items() if p.startswith('src/')},'C++ inputs changed')
    return proof

def compare_proof(proof,control):
    # Source code is frozen, but timing tools get new pins. Raw debug times
    # are still checked by the original reproduction and raw-object checks.
    for k in set(control)|set(proof):
        if k not in ('build','pins'):guard(proof[k]==control[k],'audit mismatch '+k)
    guard(set(proof['pins'])==set(control['pins']),'missing record')
    for k,h in control['pins'].items():
        if k not in ('inputs','raw-hashes'):guard(proof['pins'][k]==h,'record mismatch '+k)

def validate_pair(a,b,proofs,baseline=None):
    repro=read(b/'reproduction.json')
    guard(repro['other']==a.name and not repro['mismatches'] and repro['files']>0,'failed reproduction')
    for d,proof in zip((a,b),proofs,strict=True):
        guard(proof['build']==d.name and proof['linked']==['08804000','0880c000'],'incomplete audit')
        guard({'objects','inputs','functions','summary','symbols','raw-hashes'}<=proof['pins'].keys(),'missing pins')
        for k,h in proof['pins'].items():
            guard(sha(d/(k+'.json'))==h,'post-audit change '+d.name+' '+k)
        if baseline is not None:compare_proof(proof,baseline)
    compare_proof(proofs[1],proofs[0])
    guard(proofs[0]['pins']['inputs']==proofs[1]['pins']['inputs'],'source drift')
    # Recheck original output files after the overlap before returning to the caller.
    for d in (a,b):
        for rel,h in read(d/'raw-hashes.json').items():
            p=d/rel
            guard(p.resolve().is_relative_to(d/'objects') and sha(p)==h,'raw output changed '+rel)
        for link in read(d/'summary.json')['links']:
            guard(sha(d/('link-'+link['base'])/'slice.elf')==link['elf_sha256'],'linked image changed')
    return repro['files']

def paths(n,tag):
    guard(0<n<99999,'wrong revision')
    if tag is not None:
        guard(re.fullmatch('[a-z0-9][a-z0-9-]{0,28}',tag),'bad private tag')
        token=f'bench-{n:04d}-{tag}'
        return (OUT/(token+'-a'),OUT/(token+'-b'),OUT/'iteration'/token)
    return (OUT/f'build-{n:04d}',OUT/f'build-{n+1:04d}',OUT/'iteration'/f'verify-{n:04d}-{n+1:04d}')

def audit_file(path,log,private):
    return (log if private else AUDIT)/('v2-'+path.name+'.json')

def bench_child(n,tag,task,jobs):
    """Call the original build and independent verifier in separate processes."""
    a,b,log=paths(n,tag)
    guard(tag and log.is_dir(),'private run only')
    if task in ('one','two'):
        import build
        d=a if task=='one' else b
        build.build(d,None if task=='one' else a.name,jobs)
        return
    sys.path.insert(0,str(AUDIT))
    import snc_check_v2 as check
    guard(Path(check.__file__).resolve()==AUDIT/'snc_check_v2.py','wrong verifier')
    guard('build' not in sys.modules and 'objects' not in sys.modules,'primary modules in audit')
    data=check.Source()
    try:
        cases=check.trials(data)
        check.save(AUDIT/'v2-trials.json',cases,False)
        print(len(cases['negative_controls']),'rejected corruptions')
        for path in {'audit-a':(a,),'audit-b':(b,),'audit-ab':(a,b)}[task]:
            result=check.validate_rows(data,path,False)
            check.save(audit_file(path,log,True),result,True)
            print(path.name,result['exact'],result['linked'])
    finally:data.conn.close()

def sequence(run,serial):
    run('one')
    if serial:
        run('two')
        run('audit-ab')
    else:
        with ThreadPoolExecutor(max_workers=1) as auditors:
            first=auditors.submit(run,'audit-a')
            run('two')
            first.result()
        run('audit-b')

def pair(n,tag,serial=False,jobs=4,publish=False):
    guard(1<=jobs<=7,'job count outside tested range')
    a,b,log=paths(n,tag)
    private=tag is not None
    guard(not private or not publish,'cannot publish a benchmark')
    for p in (a,b,log,audit_file(a,log,private),audit_file(b,log,private)):
        if p.exists():raise FileExistsError(p)
    baseline=frozen_sources(n) if private else None
    log.mkdir(exist_ok=False,parents=True)
    scripts=checksums()
    cfg=dict(ordered=serial,private=private,revision=n,jobs=jobs,checksums=scripts,mode='diagnostic' if private else 'fresh')
    save(log/'inputs.json',cfg)
    start=time.perf_counter()
    def elapsed():return time.perf_counter()-start
    def run(task):
        if private:
            cmd=[SELF,'--benchmark',str(n),'--tag',tag,'--worker',task,'--jobs',str(jobs)]
        elif task in ('one','two'):
            cmd=[TOOLS/'build.py',str(n if task=='one' else n+1),'--jobs',str(jobs)]
            if task=='two':cmd+=['--compare',str(n)]
        else:
            ids={'audit-a':[n],'audit-b':[n+1],'audit-ab':[n,n+1]}[task]
            cmd=[AUDIT/'snc_check_v2.py','--write',*map(str,ids)]
        before=elapsed()
        env=dict(os.environ)
        env.pop('VCS_FIRST_AUDIT_PENDING',None)
        if task=='two' and not serial:
            env['VCS_FIRST_AUDIT_PENDING']=str(log/'audit-a.json')
        with (log/(task+'.log')).open('xb') as f:
            p=subprocess.run([sys.executable,'-B',*cmd],cwd=WORK,env=env,stdin=subprocess.DEVNULL,stdout=f,
                             stderr=subprocess.STDOUT,creationflags=subprocess.CREATE_NO_WINDOW)
        end=elapsed()
        save(log/(task+'.json'),dict(start=before,end=end,status=p.returncode,cmd=list(map(str,cmd))))
        print(task,round(end-before,3),'s',p.returncode,flush=True)
        guard(p.returncode==0,'failed '+task+' in '+str(log))
    try:
        from cpu_budget import Budget
        with Budget(1) as host:
            sequence(run,serial)
        finished=elapsed()
        overall=host.summary()
        print('Host CPU mean / peak',round(overall['average'],2),overall['maximum'])
        proofs=[read(audit_file(d,log,private)) for d in (a,b)]
        count=validate_pair(a,b,proofs,baseline)
        guard(scripts==checksums(),'script drift during verification')
        if private:guard(frozen_sources(n)==baseline,'baseline drift')
        events={p.stem:read(p) for p in log.glob('*.json') if p.stem in ('one','two','audit-a','audit-b','audit-ab')}
        overlap=0 if serial else max(0,min(events['two']['end'],events['audit-a']['end'])-
                                      max(events['two']['start'],events['audit-a']['start']))
        cpu=[]
        if jobs>3:
            for task in ('one','two'):
                lines=(log/(task+'.log')).read_text(encoding='ascii',errors='replace').splitlines()
                row,=[json.loads(line[len('SNC CPU '):]) for line in lines if line.startswith('SNC CPU ')]
                guard(row['requested']==jobs and 0<row['peak']<=jobs and row['samples'],'CPU monitor')
                cpu.append(row)
                print(task,'CPU mean / peak',round(row['average'],2),row['maximum'],flush=True)
        reread=None
        if jobs>3:
            lines=(log/'two.log').read_text(encoding='ascii',errors='replace').splitlines()
            reread,=[json.loads(line[len('READBACK CPU '):]) for line in lines if line.startswith('READBACK CPU ')]
            guard(0<reread['peak']<=reread['requested']<=12,'invalid I/O worker count')
        result=dict(**cfg,stages=events,cpu=cpu,readback=reread,host=overall,seconds_to_audit=finished,seconds_total=elapsed(),
                    overlap=overlap,files=count,exact=proofs[0]['exact'],bytes=proofs[0]['bytes'],
                    reports=[sha(audit_file(d,log,private)) for d in (a,b)])
        save(log/'report.json',result)
        print('Reproduced',count,'stable files.',round(overlap,3),'s overlap,',round(finished,3),'s through both audits.',log)
        if publish:
            with (log/'publish.log').open('xb') as f:
                subprocess.run([sys.executable,'-B',TOOLS/'publish.py',str(n+1)],cwd=WORK,
                    stdin=subprocess.DEVNULL,stdout=f,stderr=subprocess.STDOUT,
                    creationflags=subprocess.CREATE_NO_WINDOW,check=True)
            print('Published',n+1,'after both independent reports agreed.')
        return result
    except BaseException:
        with (log/'failure.txt').open('x',encoding='utf-8') as f:f.write(traceback.format_exc())
        raise

if __name__=='__main__':
    guard(__debug__,'enable Python assertions')
    parser=argparse.ArgumentParser(description=__doc__)
    mode=parser.add_mutually_exclusive_group(required=True)
    mode.add_argument('--first',type=int)
    mode.add_argument('--benchmark',type=int)
    parser.add_argument('--tag')
    parser.add_argument('--jobs',type=int,default=4,choices=range(1,8))
    parser.add_argument('--publish',action='store_true')
    parser.add_argument('--ordered',action='store_true')
    parser.add_argument('--worker',choices=('one','two','audit-a','audit-b','audit-ab'),help=argparse.SUPPRESS)
    x=parser.parse_args()
    guard((x.benchmark is not None)==(x.tag is not None),'only a benchmark requires a tag')
    guard(not x.publish or x.first is not None,'diagnostics cannot publish')
    if x.worker:bench_child(x.benchmark,x.tag,x.worker,x.jobs)
    else:pair(x.benchmark if x.tag else x.first,x.tag,x.ordered,x.jobs,x.publish)
