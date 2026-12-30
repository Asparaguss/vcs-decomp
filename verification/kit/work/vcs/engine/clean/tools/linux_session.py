"""Local WSL cache for clean VCS CPU probes. No network, listeners or scheduled work.

hold only retains the Linux instance. Each test is a separate, explicit
invocation. stop releases only this project's lock, even on a shared distro.
"""
import argparse,fcntl,hashlib,io,json,os,re,stat,subprocess,sys,tempfile,time,zipfile
from pathlib import Path

BIN='607c909e19130801fa42ba3445ea3c7b16cd553ddf33f10749809ed4081a6711'
BUNDLE='4b8af5f4ece7d3598192e7495bac18f624527cbc8c99a27d9f99b2b6de054866'
RUNNER='b05558960e6a2024eb71bae10c6207f4cb8b53c0a0322f281d4510bd76cadbcb'
HERE=Path(__file__).resolve().parents[5]
ORIGINAL=HERE/'outputs/VCS-Research/headless-r1/runtime'
CACHE=Path.home()/'.cache/vcs-clean-headless'
BASE=CACHE/(BIN[:16]+'-'+RUNNER[:16]+'-'+BUNDLE[:16])
PINS={'PPSSPPHeadless':(BIN,ORIGINAL/'PPSSPPHeadless'),
      'assets.zip':(BUNDLE,ORIGINAL/'assets.zip'),
      'bench.py':(RUNNER,HERE/'work/vcs/headless/bench.py')}

def sha(blob):return hashlib.sha256(blob).hexdigest()
def root():
    os.umask(0o077)
    for p in (CACHE,BASE):
        p.mkdir(exist_ok=True,parents=True,mode=0o700)
        st=p.lstat()
        assert stat.S_ISDIR(st.st_mode) and st.st_uid==os.getuid() and not st.st_mode&0o077
def localize():
    new=[]
    with (CACHE/'install.lock').open('a') as lock:
        fcntl.flock(lock,fcntl.LOCK_EX)
        for k,(digest,p) in PINS.items():
            dest=BASE/k
            if not dest.exists():
                raw=p.read_bytes()
                assert sha(raw)==digest
                with tempfile.NamedTemporaryFile(dir=BASE,delete=False) as t:
                    t.write(raw)
                tmp=Path(t.name)
                tmp.chmod(0o500 if k=='PPSSPPHeadless' else 0o400)
                tmp.replace(dest)
                new.append(k)
            assert not dest.is_symlink() and dest.is_file() and sha(dest.read_bytes())==digest
    return new

def locked(f):
    try:
        fcntl.flock(f,fcntl.LOCK_EX|fcntl.LOCK_NB)
        return False
    except BlockingIOError:return True

def manage(action):
    start=time.monotonic()
    with (CACHE/'session.lock').open('a') as lock:
        fifo=CACHE/'stop'
        running=locked(lock)
        if action=='status':
            print(json.dumps(dict(running=running,installed=all((BASE/k).is_file() for k in PINS))))
            return
        if action=='stop':
            if not running:
                print('No clean VCS session to stop.')
                return
            assert stat.S_ISFIFO(fifo.lstat().st_mode)
            fd=os.open(fifo,os.O_WRONLY|os.O_NONBLOCK|os.O_NOFOLLOW)
            try:assert os.write(fd,b'.')==1
            finally:os.close(fd)
            fcntl.flock(lock,fcntl.LOCK_EX)
            print('Released the private WSL session. Emulator cache retained.')
            return
        if running:raise RuntimeError('A VCS headless session is already running')
        new=localize()
        if not fifo.exists():os.mkfifo(fifo,0o600)
        assert stat.S_ISFIFO(fifo.lstat().st_mode)
        fd=os.open(fifo,os.O_RDWR|os.O_NOFOLLOW)
        try:
            print(json.dumps(dict(running=True,installed=new,cache=str(BASE),
                hashes={k:p[0] for k,p in PINS.items()},seconds=time.monotonic()-start)),flush=True)
            assert os.read(fd,1)==b'.'
        finally:os.close(fd)
        # Keep the distribution alive until any in-progress guest probes finish.
        with (CACHE/'active.lock').open('a') as activity:fcntl.flock(activity,fcntl.LOCK_EX)
        print('Session closed.',flush=True)

def batch(workers):
    with (CACHE/'active.lock').open('a') as lock:
        fcntl.flock(lock,fcntl.LOCK_SH)
        start=time.monotonic()
        with (CACHE/'session.lock').open('a') as flag:
            active=locked(flag)
        new=localize()
        setup=time.monotonic()-start
        packet=sys.stdin.buffer.read(64*1024*1024+1)
        assert 0<len(packet)<=64*1024*1024
        with tempfile.TemporaryDirectory(prefix='vcs-batch-',dir=BASE) as td:
            out=Path(td)
            with zipfile.ZipFile(io.BytesIO(packet)) as z:
                assert len(z.infolist())<=64 and sum(f.file_size for f in z.infolist())<=256*1024*1024
                raw=z.read('cases.json')
                spec=json.loads(raw)
                assert spec.get('runtime',BIN)==BIN and spec.get('runner',RUNNER)==RUNNER
                (out/'cases.json').write_bytes(raw)
                assert len(spec['tests'])+1==len(z.infolist())
                for k,r in spec['tests'].items():
                    assert re.fullmatch('[a-zA-Z0-9_-]+',k)
                    body=z.read(k+'.elf')
                    assert sha(body)==r['sha256']
                    (out/(k+'.elf')).write_bytes(body)
            ready=time.monotonic()-start
            path=out/'result.json'
            p=subprocess.run([sys.executable,'-I','-B',BASE/'bench.py',BASE/'PPSSPPHeadless',
                              out,path,'--workers',str(workers)],cwd=out,stdin=subprocess.DEVNULL,
                              stdout=sys.stderr,stderr=sys.stderr,timeout=200)
            if path.exists():
                r=json.loads(path.read_bytes())
                r['linux_cache']=dict(new=new,retained=active,setup=setup,ready=ready,
                    packet_sha256=sha(packet),bytes=len(packet),elapsed=time.monotonic()-start,
                    runner=RUNNER,root=str(BASE))
                print(json.dumps(r,separators=(',',':')),flush=True)
            p.check_returncode()

if __name__=='__main__':
    if not __debug__:raise RuntimeError('Assertions required')
    arg=argparse.ArgumentParser()
    arg.add_argument('action',choices=['hold','status','stop','batch'])
    arg.add_argument('--workers',type=int,choices=(1,2,3,4),default=2)
    a=arg.parse_args()
    root()
    if a.action=='batch':batch(a.workers)
    else:manage(a.action)
