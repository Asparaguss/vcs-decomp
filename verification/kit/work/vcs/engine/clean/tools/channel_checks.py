"""Lift the verified US reader, channel and archive queue with explicit I/O boundaries."""
from queue_checks import *
from itertools import product

READER=0x08bd4000
FREE=READER+0x1af4
PENDING=FREE+8
CURRENT=READER+0x1b04
URGENT=CURRENT+4
CHANNELS=[READER+0x30+12*i for i in range(16)]
TICKETS=[READER+0xf0+52*i for i in range(128)]
CH=CHANNELS[0]
FIRST=TICKETS[0]
DST=0x08bd7000
NAME=DST+0x200
OUTNAME=DST+0x400
PATH=DST+0x680
INDEX=DST+0x700
ENTRIES=INDEX+16
CALLBACK=0x08bf8200
TABLE=0x08b7a878
MASK=0xffffffff

class Channels(Replay):
    def __init__(self,program,symbols,ref):
        super().__init__(program,symbols)
        self.r[28]=BASE+ref.gp
        # The earlier queue fixtures substituted these six game functions.
        # Execute them all here, using the same stock archive manager.
        for n in ('requestRead','readResult','waitArchiveRead','seekImage','tagRead','cancelRead'):
            addr=symbols[n]
            del self.hooks[addr],self.hook_names[addr]
        self.store(symbols['service_08bb3474'],READER)
        self.store(symbols['readClock'],123456)
        self.store(MAN+0x94,CH)
        self.store(READER+8,55)
        self.store(READER+12,0x10)
        self.store(READER+24,0x20)
        self.store(CH,7);self.store(CH+4,0x300000)
        self.set_free(CHANNELS[1:])
        self.ring(FREE,TICKETS)
        self.ring(PENDING,[])
        self.io_writes=[]
        self.thread=55
        self.locked=False
        self.on_wait=None
        self.reenter=False
        self.completed=[]
        self.table=[]
        # Only the name checksum needs this read-only switch table. Reference
        # interpretation uses the PRX row destinations adjusted to the guest base.
        ro=ref.byname['.rodata']
        for k in range(11):
            pos=TABLE+4*k-BASE-ro.addr
            p=BASE+word(ref.data('.rodata'),pos)
            assert 0x088b55e4<=p<0x088b5a40
            self.table.append(p)
        key=word(ref.data('.sdata'),symbols['pathKey']-BASE-ref.byname['.sdata'].addr)
        assert key+BASE==symbols['stringKey']
        self.store(symbols['pathKey'],key+BASE)
        for n,length in [('hostLabel',5),('discLabel',5),('prfatLabel',6),('msLabel',3)]:
            p=symbols[n];i=p-BASE-ref.byname['.sdata'].addr
            self.put(p,ref.data('.sdata')[i:i+length+1])
        p=symbols['characterFlags']
        i=p-BASE-ref.byname['.data'].addr
        self.put(p,ref.data('.data')[i:i+257])
        def hook(name,count,fn,addr=None):
            pc=addr or symbols[name]
            assert pc not in self.hooks
            self.hook_names[pc]=name
            def wrapped(m):
                args=tuple(m.r[4:4+count])
                self.calls.append([name,*args])
                val=fn(*args)
                self.r[2]=(val or 0)&MASK
            self.hooks[pc]=wrapped
        def enter(sem,count,timeout):
            assert [sem,count,timeout]==[0x10,1,0] and not self.locked
            self.locked=True
        def leave(sem,count):
            assert [sem,count]==[0x10,1] and self.locked
            self.locked=False
        def wake(event,bits):
            assert event==0x20 and bits==1
        def wait(event,bits,mode,dst,timeout):
            assert event==0x20 and not dst and not self.locked
            if bits==4:assert not timeout and mode==0
            else:
                assert bits==2 and mode==32 and self.load(timeout)==1000
                assert self.on_wait
                self.on_wait()
        def notify(key):
            assert not self.locked and not self.load(key)
            if self.reenter:
                # The callback can release the ticket before cancelTicket returns.
                saved=self.r[:]
                try:
                    assert self.invoke('readResult',key,DST)==1
                finally:self.r[:]=saved
        for n,count,fn in [('waitOne',3,enter),('signalOne',2,leave),('setBits',2,wake),
                            ('waitReadBits',5,wait),('currentThread',0,lambda:self.thread),
                            ('serviceEvents',0,lambda:0),('advanceDevice',0,lambda:0)]:
            hook(n,count,fn)
        hook('notify',1,notify,CALLBACK)
    def load(self,p,n=4,signed=False):
        if TABLE<=p<TABLE+44:
            assert n==4 and not p%4
            return self.table[(p-TABLE)//4]
        return super().load(p,n,signed)
    def store(self,p,x,n=4):
        if hasattr(self,'io_writes') and READER<=p<READER+6928:
            self.io_writes.append([p-READER,n,x&((1<<(8*n))-1)])
        super().store(p,x,n)
    def put(self,p,data):
        i=self.offset(p,1)
        assert i+len(data)<=len(self.mem)
        self.mem[i:i+len(data)]=data
    def text(self,p):
        i=self.offset(p,1)
        return bytes(self.mem[i:self.mem.index(0,i)])
    def set_free(self,channels):
        self.store(READER+0x1af0,channels[0] if channels else 0)
        for j,c in enumerate(channels):self.store(c,channels[j+1] if j+1<len(channels) else 0)
    def ring(self,head,nodes):
        pointers=[head,*nodes]
        for j,p in enumerate(pointers):
            self.store(p,pointers[(j+1)%len(pointers)])
            self.store(p+4,pointers[j-1])
    def check_ring(self,head,nodes):
        pointers=[head,*nodes]
        assert len(set(pointers))==len(pointers)
        for j,p in enumerate(pointers):
            assert self.load(p)==pointers[(j+1)%len(pointers)] and self.load(p+4)==pointers[j-1],hex(p)
    def rings(self,free,pending):
        assert not set(free).intersection(pending)
        self.check_ring(FREE,free)
        self.check_ring(PENDING,pending)
        assert not self.locked
    def complete_device(self,t,result):
        # Synthetic worker boundary. Only use after a read has been submitted.
        assert not self.locked and self.load(t) and t in TICKETS
        self.completed.append([t,result])
        nxt=self.load(t);prev=self.load(t+4)
        self.store(prev,nxt);self.store(nxt+4,prev)
        self.store(t,0);self.store(t+40,result)
        if self.load(CURRENT)==t:self.store(CURRENT,0)
    def directory(self):
        names=[b'DISC0:/PSP_GAME/USRDIR/MAIN.IMG',b'HOST0:/S',b'MS0:/ABC',b'PRFAT0:/DATA.BIN']
        keys=[]
        for i,name in enumerate(names):
            self.put(NAME,name+b'\0')
            keys.append((self.invoke('stringKey',NAME),10+i,4096+i))
        assert len({k for k,_,_ in keys})==4
        self.store(self.symbols['activeIndex'],INDEX)
        self.store(INDEX,len(keys));self.store(INDEX+4,ENTRIES)
        for i,row in enumerate(sorted(keys)):
            for j,value in enumerate(row):self.store(ENTRIES+12*i+4*j,value)
        return names

def replay_reader(n):
    path=OUT/f'build-{n:04d}'
    symbols={k:int(p,16) for k,p in read(path/'symbols.json').items()}
    identify_destructor(symbols)
    targets=verified(n)
    ref=Reference()
    engine=Program()
    records=[]
    def create():return Channels(engine,symbols,ref)
    def record(label,m,**values):
        assert not m.locked
        assert len(m.called('signalOne'))==len(m.called('waitOne'))
        assert records==[] or label not in {r['case'] for r in records}
        records.append(dict(case=label,calls=m.calls,writes=m.writes,reader_writes=m.io_writes,
                            device_completions=m.completed,visited=sorted(hx(k) for k in m.visited),
                            hooks=sorted(m.hook_names[k] for k in m.external),**values))
    m=create()
    assert m.invoke('channelManager')==m.invoke('ensureChannels')==READER
    m.set_free(CHANNELS)
    names=m.directory()
    for i,name in enumerate(names):
        ch=CHANNELS[i]
        m.put(NAME,name.lower().replace(b'/',b'\\')+b'   \0')
        assert m.invoke('openPath',PATH,NAME)==1 and m.load(PATH)==ch
        assert [m.load(ch+k) for k in (0,4,8)]==[10+i,4096+i,0]
        assert m.invoke('readChannelSize',ch)==4096+i
    m.put(NAME,b'disc0:/missing\0')
    before=m.load(READER+0x1af0)
    assert m.invoke('openPath',PATH,NAME)==1 and not m.load(PATH)
    assert m.load(READER+0x1af0)==before
    m.put(NAME,b'DISC0:/missing\0')
    m.store(PATH,0xdeadbeef)
    assert m.invoke('openPath',PATH,NAME)==MASK and m.load(PATH)==0xdeadbeef
    assert m.load(READER+0x1af0)==before
    m.put(NAME,names[0]+b'\0')
    for ch in CHANNELS[4:]:assert m.invoke('openReadChannel',NAME)==ch
    assert not m.invoke('openReadChannel',NAME)
    for ch in CHANNELS[:-1]:
        m.store(PATH,ch)
        assert not m.invoke('releasePath',PATH)
        assert m.load(READER+0x1af0)==ch
    assert m.invoke('openReadChannel',NAME)==CHANNELS[-2]
    record('directory-and-16-channels',m)

    m=create()
    normalization=[(b'',b''),(b'     ',b''),(b'a/b  C   ',b'A/B  C'),(b'\\alpha\\beta\\ ',b'/ALPHA/BETA/'),
                   (b'  x   \t ',b'  X   \t'),(b'\x80z{!',b'\x80Z{!'),(b'z'*511,b'Z'*511)]
    for raw,expected in normalization:
        m.put(NAME,raw+b'\0');m.put(OUTNAME-1 if len(raw)<511 else OUTNAME,b'\xee'*513)
        m.invoke('normalizeReadName',OUTNAME,NAME)
        assert m.text(OUTNAME)==expected
        assert m.load(OUTNAME+len(raw)+1,1)==0xee
    record('normalization',m,examples=len(normalization))
    m=create()
    m.store(CH+4,4097)
    samples=[]
    for mode,off in product((0,1,2,3),(-0x80000000,-4098,-4096,-1,0,1,4096,4097,4098,0x7fffffff)):
        m.store(CH+8,11)
        pos=(11+off if mode==1 else 4097-off if mode==2 else off)&MASK
        signed=pos if pos<0x80000000 else pos-0x100000000
        target=min(max(signed,0),4097)
        assert m.invoke('seekImage',CH,off,mode)==target
        assert m.invoke('readChannelPosition',CH)==target
        samples.append([mode,off,target])
    record('signed-seek',m,values=samples)
    m=create()
    checks=0
    for ready,busy,stop in product((0,1,2),repeat=3):
        for j,value in enumerate((ready,busy,stop,0xf4)):
            m.store(READER+43+j,value,1)
        assert m.invoke('readerState')==0xf4
        assert m.invoke('readBlocked')==int(bool(busy or stop or not ready))
        checks+=1
    record('state-flags',m,examples=checks)
    for paused,running,block in product((0,1,2),repeat=3):
        m=create()
        m.store(READER+42,running,1)
        m.invoke('setReadPause',paused,block)
        assert m.load(READER+41,1)==paused
        assert m.called('setBits')==[[0x20,1]]
        assert m.called('waitReadBits')==([[0x20,4,0,0,0]] if paused and running and block else [])
        record(f'pause-stock-{paused}-{running}-{block}',m)
    for movable,delay,count in product((0,1,0x100,0x1ff),(-1,0,1,500),(0,17,31,32,0xffffffff)):
        m=create()
        m.store(CH+4,35);m.store(CH+8,4)
        m.store(symbols['readClock'],0xfffffffe)
        assert m.invoke('pendingReads')==0
        key=m.invoke('requestRead',CH,IMAGE,count,delay,0,movable)
        assert key==FIRST
        m.rings(TICKETS[1:],[key])
        assert m.invoke('pendingReads')==1
        size=min(31,count)
        due=(0xfffffffe+delay)&MASK if delay else 0
        assert m.load(CH+8)==4+size
        assert m.load(key+12,1)==movable&255
        assert [m.load(key+k) for k in (8,16,20,24,28,32,36,40,48)]==[IMAGE,CH,4,size,0,due,0,0,0]
        assert not m.load(key+44,1)
        assert m.called('retainField')==([[key+8,0,1]] if movable&255 else [])
        m.store(DST,0x1234)
        assert not m.invoke('readResult',key,DST) and m.load(DST)==0x1234
        assert not m.called('forgetField')
        m.invoke('expediteRead',key)
        assert m.load(URGENT)==key and m.load(key+32)==0xfffffffe
        m.complete_device(key,size)
        assert m.invoke('readResult',key,DST)==1 and m.load(DST)==size
        assert not m.load(key+16) and m.called('forgetField')==[[key+8,0]]
        m.rings(TICKETS[1:]+[key],[])
        assert not m.invoke('readResult',key,DST) and len(m.called('forgetField'))==1
        assert not m.invoke('pendingReads')
        record(f'queue-{movable}-{delay}-{count}',m)
    m=create()
    m.store(CH+4,65536)
    for i,t in enumerate(TICKETS):
        assert m.invoke('requestRead',CH,IMAGE+i*16,16,i,0,0)==t
        m.rings(TICKETS[i+1:],TICKETS[:i+1])
    pos=m.load(CH+8)
    assert not m.invoke('requestRead',CH,IMAGE,21,0,0,1)
    assert m.load(CH+8)==pos and pos==2048
    assert len(m.called('setBits'))==128 and not m.called('retainField')
    m.invoke('cancelRead',TICKETS[42])
    remaining=TICKETS[:42]+TICKETS[43:]
    m.rings([],remaining)
    assert not m.invoke('requestRead',CH,IMAGE,21,0,0,1)
    assert m.invoke('readResult',TICKETS[42],0)==1
    m.rings([TICKETS[42]],remaining)
    assert m.invoke('requestRead',CH,IMAGE,21,0,0,1)==TICKETS[42]
    m.rings([],remaining+[TICKETS[42]])
    record('capacity-and-reuse',m)

    for priority,active,notify in product((0,2,3,7),(False,True),(0,1,2)):
        m=create()
        m.invoke('cancelRead',0)
        m.reenter=notify==2
        key=m.invoke('requestRead',CH,IMAGE,40,0,CALLBACK if notify else 0,1)
        m.store(key+36,priority);m.store(key+28,7)
        m.store(READER+44,1,1)
        if active:m.store(CURRENT,key)
        m.invoke('cancelRead',key)
        if active:
            assert m.load(CURRENT)==key and m.load(key+24)==0 and not m.load(key+40)
            assert m.load(READER+44,1)==1 and not m.called('notify')
            m.rings(TICKETS[1:],[key])
            assert not m.invoke('readResult',key,DST)
            m.complete_device(key,7)
        else:
            assert m.load(key+24)==40 and m.load(key+40)==7
            assert m.load(READER+44,1)==int(priority<3)
            assert m.called('notify')==([[key]] if notify else [])
            if not m.reenter:
                m.rings(TICKETS[1:],[])
                m.invoke('cancelRead',key)
                assert len(m.called('notify'))==int(bool(notify))
        if active or not m.reenter:
            assert not m.called('forgetField')
            assert m.invoke('readResult',key,DST)==1
        assert m.load(DST)==7 and m.called('forgetField')==[[key+8,0]]
        m.rings(TICKETS[1:]+[key],[])
        assert m.load(CH+8)==40
        record(f'cancel-{priority}-{int(active)}-{notify}',m)
    for thread,result in product((55,98),(-1,0,9,16)):
        m=create()
        m.thread=thread
        def finish():
            assert m.load(FIRST+44,1)==1 and m.load(FIRST+24)==16
            m.complete_device(FIRST,result)
        m.on_wait=finish
        assert m.invoke('readChannel',CH,IMAGE,16)==result&MASK
        assert len(m.called('currentThread'))==3
        assert len(m.called('advanceDevice'))==len(m.called('serviceEvents'))==(2 if thread==55 else 0)
        assert len(m.called('waitReadBits'))==1
        m.rings(TICKETS[1:]+[FIRST],[])
        record(f'blocking-{thread}-{result}',m)
    for active,blocking,flags in product((0,1),(0,1),(0,0x20)):
        m=create()
        m.ask(flags=flags)
        m.links(NODES);m.pending(ticket=FIRST)
        m.rings(TICKETS[1:],[FIRST])
        assert m.load(FIRST+32)==123456+(1 if flags else 500)
        assert m.load(FIRST+20)==(0x150+KEY)*2048 and m.load(FIRST+24)==4096
        assert m.load(CH+8)==(0x150+KEY)*2048+4096
        assert m.load(FIRST+8)==IMAGE and m.load(FIRST+16)==CH
        if active:m.store(CURRENT,FIRST)
        m.release()
        m.links(NODES);m.pending(id=-1,ticket=FIRST)
        assert m.load(STATUS,1)==0 and not m.called('releaseImage') and not m.called('deletePending')
        if active:
            assert m.load(FIRST+24)==0 and m.load(CURRENT)==FIRST
            assert not m.step_queue(0)
            m.links(NODES);m.pending(id=-1,ticket=FIRST)
            assert not m.called('releaseImage') and not m.called('forgetField')
            m.complete_device(FIRST,0)
        assert not m.step_queue(blocking)
        m.rings(TICKETS[1:]+[FIRST],[])
        m.links()
        assert m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
        assert m.called('forgetField')==[[FIRST+8,0],[NODES+12,0]]
        assert m.called('deletePending')==[[NODES]]
        assert not m.called('installImage') and not m.load(NODES+16)
        assert not m.step_queue() and len(m.called('releaseImage'))==1
        record(f'archive-cancel-{active}-{blocking}-{flags}',m)
    for count,accept,blocking in product((-1,0,1,2048,2049,4095,4096,4097),(0,1),(0,1)):
        m=create()
        m.install=accept
        m.ask(flags=0x22)
        m.links(NODES);m.rings(TICKETS[1:],[FIRST])
        assert not m.step_queue() and not m.called('forgetField')
        m.complete_device(FIRST,count)
        eligible=2048<count<=4096
        retry=blocking and not (eligible and accept)
        def second_delivery():
            assert retry and len(m.completed)==1
            m.rings(TICKETS[2:]+[FIRST],[TICKETS[1]])
            assert m.load(TICKETS[1]+44,1)==1
            m.install=1
            m.complete_device(TICKETS[1],4096)
        m.on_wait=second_delivery
        assert m.step_queue(blocking)==int(bool((eligible and accept) or retry))
        assert len(m.called('installImage'))==int(eligible)+int(retry)
        assert m.called('forgetField')==[[FIRST+8,0],[NODES+12,0]]+([[TICKETS[1]+8,0],[NODES+44,0]] if retry else [])
        assert m.called('deletePending')==[[NODES]]+([[NODES+32]] if retry else [])
        if eligible and accept:
            m.links();m.rings(TICKETS[1:]+[FIRST],[])
            assert not m.called('releaseImage') and not m.load(NODES+12)
        elif retry:
            m.links();m.rings(TICKETS[2:]+TICKETS[:2],[])
            assert m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
            assert m.called('installImage')[-1]==[MAN,KEY,IMAGE+4096]
        else:
            m.links(NODES+32);m.pending(NODES+32,image=IMAGE+4096,ticket=TICKETS[1])
            m.rings(TICKETS[2:]+[FIRST],[TICKETS[1]])
            assert m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
            assert m.load(FLAGS,1)==0x22
        record(f'archive-result-{count}-{accept}-{blocking}',m)
    m=create()
    m.invoke('yieldRead')
    assert m.called('waitReadBits')==[[0x20,4,0,0,0]]
    record('explicit-idle-wait',m)
    m=create()
    m.ask()
    m.ask(5,0x20)
    m.links(NODES,NODES+32)
    m.rings(TICKETS[2:],TICKETS[:2])
    m.complete_device(TICKETS[1],4096)
    assert m.step_queue(0,1)
    m.links(NODES);m.rings(TICKETS[2:]+[TICKETS[1]],[FIRST])
    assert m.called('installImage')==[[MAN,5,IMAGE+4096]]
    m.complete_device(FIRST,4096)
    assert m.step_queue(1,0)
    m.links();m.rings(TICKETS[2:]+[TICKETS[1],FIRST],[])
    assert m.called('installImage')==[[MAN,5,IMAGE+4096],[MAN,4,IMAGE]]
    record('out-of-order-archive-images',m)
    return records,engine,targets,symbols

def review(n):
    rows,engine,targets,symbols=replay_reader(n)
    visited={int(p,16) for r in rows for p in r['visited']}
    owners=set();covered=set()
    for pc,entry in registry().items():
        for span in entry['ranges'].split():
            a,b=(int(x,16) for x in span.split('-'))
            ins={v for v in visited if a<=v<b}
            if ins:owners.add(pc);covered.update(ins)
    assert covered==visited
    assert (owners-targets.keys()) <= {0x088b55e4,0x08939c58,0x08b58100,0x08b58974,0x08b70b9c}
    assert {pc for pc in targets if 0x08938e4c<=pc<=0x08939c58} <= owners
    observed={hx(p):targets[p]['stock_sha256'] for p in sorted(owners) if p in targets}
    unknown=[hx(p) for p in sorted(owners) if p not in targets]
    hooks=sorted(set(k for row in rows for k in row['hooks']))
    return dict(revision=n,matched=observed,stock_only=unknown,lifted_sha256=sha(engine.source),cases=rows,
                method='Lifted US routines on guest memory. Explicit kernel, device completion, callback and allocation boundaries. No game timing or hardware evidence.',
                instrumented=hooks)

if __name__=='__main__':
    n=int(sys.argv[1])
    data=review(n)
    path=ROOT_FAMILY/f'channel-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['cases']),'cases',len(data['matched']),'whole matches',len(data['instrumented']),'hooks')
    print(data['stock_only'],'stock only')
