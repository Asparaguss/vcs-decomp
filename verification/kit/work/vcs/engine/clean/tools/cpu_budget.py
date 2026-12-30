"""Bound clean build concurrency with Windows system-wide CPU readings.

No process settings or system settings are modified. Workers already inside
SNC finish their private object before the new admission limit takes effect.
"""
import ctypes,os,time,threading,contextlib

def counters():
    x=[ctypes.c_ulonglong() for _ in range(3)]
    if not ctypes.windll.kernel32.GetSystemTimes(*map(ctypes.byref,x)):
        raise OSError('GetSystemTimes failed')
    return tuple(v.value for v in x)

def percent(a,b):
    idle,kernel,user=[y-x for x,y in zip(a,b)]
    if min(kernel,user,idle)<0 or not kernel+user or idle>kernel+user:
        raise ValueError('invalid CPU counters',a,b)
    return 100*(1-idle/(kernel+user))

def adjust(limit,ceiling,busy):
    # Leave room for unrelated work during the next sample. Wait at high
    # host load rather than interrupt a compiler while it writes an object.
    if busy>=82:return 0
    if busy>=75:return max(1,limit-2) if limit else 0
    if busy>=70:return max(1,limit-1) if limit else 0
    if busy<66:return min(ceiling,limit+1)
    return limit

class Budget:
    def __init__(self,jobs,interval=.2,*,pending=None):
        if not 1<=jobs<=min(12,os.cpu_count() or 1):raise ValueError('invalid job limit')
        self.jobs=jobs
        self.pending=pending
        self.reserved=0
        self.limit=min(jobs,3)
        self.interval=interval
        self.live=self.peak=self.blocked=0
        self.samples=[]
        self.retries=[]
        self.issue=None
        self.c=threading.Condition()
        self.done=threading.Event()
        self.thread=threading.Thread(target=self.monitor,name='cpu-sample')
    def __enter__(self):
        self.t0=time.perf_counter()
        self.prev=counters()
        self.pre=self.sample()
        # Full host utilization is permitted. Preserve the requested job
        # count, raw measurements, retry behavior and fail-closed counters.
        self.policy=os.environ.get('VCS_CPU_POLICY','full')
        self.limit=self.capacity(self.pre)
        self.thread.start()
        return self
    def capacity(self,busy):
        if not 0<=busy<=100:raise ValueError('invalid CPU load')
        if self.policy=='full':return self.jobs
        if self.policy=='adaptive':return self.admit(busy)
        raise ValueError('unknown CPU policy')
    def admit(self,busy):
        ceiling=self.jobs
        if self.pending is not None and not self.pending.is_file():
            # The first audit is CPU-intensive. It returns its share as soon as
            # its process exits, without affecting the compiler's inputs.
            ceiling=max(1,min(5,ceiling-1))
            self.reserved+=1
        return min(ceiling,adjust(self.limit,ceiling,busy))
    def sample(self):
        # If a short interval cannot be accounted for, admit nothing. Re-read
        # against the last good counters over a longer interval, never clip.
        for attempt in range(4):
            if attempt==0:self.done.wait(self.interval)
            else:time.sleep(self.interval)
            if self.done.is_set() and not attempt:return None
            now=counters()
            try:busy=percent(self.prev,now)
            except ValueError:
                with self.c:
                    self.limit=0
                    self.retries.append((round(time.perf_counter()-self.t0,4),self.prev,now))
                if attempt==3 or min(b-a for a,b in zip(self.prev,now))<0:raise
                continue
            self.prev=now
            return busy
    def monitor(self):
        try:
            while True:
                busy=self.sample()
                if busy is None:return
                with self.c:
                    self.limit=self.capacity(busy)
                    self.samples.append((round(time.perf_counter()-self.t0,4),round(busy,3),self.live,self.limit))
                    self.c.notify_all()
        except BaseException as e:
            with self.c:self.issue=e;self.c.notify_all()
    @contextlib.contextmanager
    def slot(self):
        with self.c:
            if self.live>=self.limit:self.blocked+=1
            while self.live>=self.limit and not self.issue:
                self.c.wait()
            if self.issue:raise self.issue
            self.live+=1
            self.peak=max(self.peak,self.live)
        try:yield
        finally:
            with self.c:
                self.live-=1
                self.c.notify_all()
    def __exit__(self,*args):
        self.done.set()
        self.thread.join()
        if self.issue:raise self.issue
        if self.live:raise RuntimeError('active workers on exit')
    def summary(self):
        all_cpu=[s[1] for s in self.samples]
        return dict(requested=self.jobs,peak=self.peak,blocked=self.blocked,interval=self.interval,pre=self.pre,
                    average=sum(all_cpu)/len(all_cpu) if all_cpu else None,maximum=max(all_cpu,default=self.pre),
                    samples=self.samples,retries=self.retries,reserved_intervals=self.reserved,policy=self.policy)
