"""Stock queue, pending-node and archive lifecycle replay on explicit guest memory.
Only external services named in the output are replaced. No PSP or emulator.
"""
from families import *
import sys
sys.path.insert(0,str(ROOT.parent/'reconstructed'))
from stock_vm import Machine,Program
import argparse

MAN=0x08bf0000
ENT=MAN+0x1000
QUEUE=MAN+0xa4
IDLE=MAN+0x9c
NODES=MAN+0x2000
IMAGE=MAN+0x4000
FILE=0x102
TICKET=0x81a
KEY=4
FLAGS=ENT+KEY*20+9
STATUS=FLAGS-1
PROCESS=MAN+0xb9

def identify_destructor(symbols):
    # Earlier archives used the logical C ABI name. Current units use
    # the real SNC C++ destructor at the same entry in all four calls.
    native='__0o5Dvcs5HarchiveHPendingdtv'
    assert ('dropPending' in symbols) != (native in symbols)
    if native in symbols:symbols['dropPending']=symbols[native]
    assert symbols['dropPending']==0x08ad3cc4

class Replay(Machine):
    def __init__(self,program,symbols,delay=False):
        super().__init__(program,0x08ba0000,0x80000)
        self.r[28]=0x08bb1d60
        self.symbols=symbols
        self.store(MAN+0x98,ENT)
        self.store(MAN+0x94,FILE)
        for i in range(4):self.store(MAN+8+4*i,2+2*i)
        for i in range(20):self.store(MAN+32+i*4,-1)
        for head in (QUEUE,IDLE):self.store(head,head);self.store(head+4,head)
        for i in range(2,8):
            self.store(ENT+i*20+12,0x150+i);self.store(ENT+i*20+16,2)
        self.read_count=4096
        self.complete=True
        self.install=1
        self.delay=delay
        self.node_count=0;self.allocated=0
        self.calls=[];self.writes=[]
        self.hook_names={}
        def hook(name,count,fn):
            addr=symbols[name]
            self.hook_names[addr]=name
            def wrapped(m):
                args=tuple(m.r[4:4+count])
                self.calls.append([name,*args])
                result=fn(*args)
                self.r[2]=0 if result is None else int(result)&0xffffffff
            self.hooks[addr]=wrapped
        def node(size):
            assert size==20
            self.node_count+=1
            return NODES+(self.node_count-1)*32
        def allocate(heap,size):
            assert heap==symbols['collisionHeap'] and size==4096
            self.allocated+=1
            return IMAGE+(self.allocated-1)*4096
        def read_result(ticket,dst):
            if self.complete:self.store(dst,self.read_count)
            return self.complete
        def schedule(file,image,size,priority,callback,async_):
            assert file==FILE and image>=IMAGE and size==4096 and not callback and async_==1
            return TICKET+self.allocated-1
        def charge(manager,index,amount):
            assert manager==MAN and index==KEY and amount==0xfffff000
        def deleted(p):
            assert self.load(p)==0
        for n,k,fn in [
            ('reserveObject',1,node),('allocateImage',2,allocate),('readDeferred',0,lambda:self.delay),
            ('deletePending',1,deleted),('largestSpace',1,lambda h:0x100000),
            ('requestRead',6,schedule),('readResult',2,read_result),
            ('waitArchiveRead',1,lambda t:self.read_count),
            ('installImage',3,lambda m,i,p:self.install),
            ('adjustImageCharge',3,charge)]:
            hook(n,k,fn)
        for name,count in [('seekImage',3),('tagRead',2),('setMovable',3),('retainField',3),
                           ('forgetField',2),('flushGraphics',0),('cancelRead',1),('releaseImage',2),
                           ('releaseCollisionBank',1)]:
            hook(name,count,lambda *args:0)
    def store(self,p,x,n=4):
        if hasattr(self,'writes') and MAN<=p<IMAGE:
            self.writes.append([hx(p),n,x&((1<<(8*n))-1)])
        super().store(p,x,n)
    def invoke(self,name,*args):
        return self.run(self.symbols[name],*args,budget=10000)
    def ask(self,id=KEY,flags=0,label=0):
        self.invoke('requestImage',MAN,id,flags,label)
    def step_queue(self,block=0,urgent=0):
        assert self.load(PROCESS,1)==0
        result=self.invoke('processImages',MAN,block,urgent)
        assert self.load(PROCESS,1)==0
        return result
    def release(self,id=KEY):self.invoke('releaseArchiveImage',MAN,id)
    def called(self,name):return [r[1:] for r in self.calls if r[0]==name]
    def links(self,*nodes):
        order=[QUEUE,*nodes]
        for j,p in enumerate(order):
            assert self.load(p)==order[(j+1)%len(order)] and self.load(p+4)==order[j-1],(hex(p),self.calls)
    def pending(self,node=NODES,id=KEY,image=IMAGE,ticket=TICKET):
        assert [self.load(node+k) for k in (8,12,16)]==[id&0xffffffff,image,ticket],self.calls

def replay(n):
    path=OUT/f'build-{n:04d}'
    symbols={k:int(p,16) for k,p in read(path/'symbols.json').items()}
    identify_destructor(symbols)
    targets=verified(n)
    names='requestImage releaseArchiveImage makePending dropPending processImages entryAt requestDependencies dependenciesReady reserveImageSpace'.split()
    proofs={k:targets[symbols[k]]['stock_sha256'] for k in names if symbols[k] in targets}
    draft=[k for k in names if k not in proofs]
    assert draft in ([],['dropPending'])
    engine=Program()
    records=[]
    def record(label,m):
        assert len(records)==len({r['case'] for r in records})
        records.append(dict(case=label,calls=m.calls,writes=m.writes,visited=sorted(hx(k) for k in m.visited),
                            hooks=sorted(m.hook_names[k] for k in m.external)))
    for id in (2,4,6):
        for urgent in (False,True):
            m=Replay(engine,symbols)
            m.store(ENT+20*id+9,0x28,1)
            m.ask(id,0x20 if urgent else 0)
            m.links(NODES);m.pending(id=id)
            assert m.load(ENT+20*id+8,1)==3 and m.load(ENT+20*id+9,1)==(0x20 if urgent else 0)
            assert m.called('requestRead')[0][3]==(1 if urgent else 500 if id==4 else 0)
            assert m.called('seekImage')==[[FILE,(0x150+id)*2048,0]]
            label={2:'textureLabel',4:'collisionLabel',6:'animationLabel'}[id]
            assert m.called('tagRead')==[[TICKET,symbols[label]]]
            m.ask(id,2)
            assert m.load(ENT+20*id+9,1)==(0x22 if urgent else 2) and len(m.called('requestRead'))==1
            record(f'request-{id}-urgent-{int(urgent)}',m)
    for blocking in (0,1):
        m=Replay(engine,symbols)
        m.ask();m.release()
        m.links(NODES);m.pending(id=-1)
        assert not m.load(STATUS,1)
        assert m.called('cancelRead')==[[TICKET]]
        assert not m.called('releaseImage') and not m.called('deletePending')
        if not blocking:
            m.complete=False
            assert not m.step_queue()
            m.links(NODES);m.pending(id=-1)
            assert not m.called('releaseImage')
            m.complete=True
        assert not m.step_queue(blocking)
        m.links()
        assert m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
        assert m.called('forgetField')==[[NODES+12,0]]
        assert m.called('deletePending')==[[NODES]]
        assert not m.called('installImage') and m.load(NODES+16)==0
        assert not m.step_queue()
        assert len(m.called('releaseImage'))==1
        record(f'cancel-{blocking}',m)
    for received in (-1,0,1,2047,2048,2049,4095,4096,4097):
        for accept in (0,1):
            m=Replay(engine,symbols)
            m.ask(flags=0x22)
            m.read_count=received
            m.install=accept
            eligible=2048<received<=4096
            assert m.step_queue()==(accept if eligible else 0)
            assert len(m.called('installImage'))==int(eligible)
            assert m.called('forgetField')==[[NODES+12,0]]
            assert m.called('deletePending')==[[NODES]]
            assert not m.called('cancelRead')
            if eligible and accept:
                m.links()
                assert not m.called('releaseImage')
                assert not m.load(NODES+12) and not m.load(NODES+16)
                assert len(m.called('requestRead'))==1
            else:
                m.links(NODES+32)
                m.pending(NODES+32,image=IMAGE+4096,ticket=TICKET+1)
                assert m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
                assert len(m.called('requestRead'))==2 and m.load(FLAGS,1)==0x22
            record(f'completion-{received}-{accept}',m)
    m=Replay(engine,symbols,True)
    m.ask()
    m.pending(image=0,ticket=0);m.links(NODES)
    assert not m.load(STATUS,1) and not m.called('requestRead')
    m.delay=False
    assert not m.step_queue()
    m.links(NODES+32);m.pending(NODES+32)
    assert not m.called('releaseImage') and m.called('deletePending')==[[NODES]]
    record('deferred-resubmission',m)
    m=Replay(engine,symbols)
    m.ask();m.ask(5,0x20)
    m.links(NODES,NODES+32)
    assert m.step_queue(0,1)
    m.links(NODES)
    assert m.called('installImage')==[[MAN,5,IMAGE+4096]]
    assert m.step_queue(1,0)
    m.links()
    assert m.called('waitArchiveRead')==[[TICKET]]
    assert m.called('deletePending')==[[NODES+32],[NODES]]
    assert not m.called('releaseImage')
    record('urgent-only-then-blocking',m)
    m=Replay(engine,symbols)
    e=ENT+20*KEY
    m.store(STATUS,1,1)
    m.store(IDLE,e);m.store(IDLE+4,e)
    m.store(e,IDLE);m.store(e+4,IDLE)
    m.release()
    assert m.called('releaseCollisionBank')==[[0]] and m.load(STATUS,1)==0
    assert not m.load(e) and m.load(IDLE)==m.load(IDLE+4)==IDLE
    assert len(m.called('adjustImageCharge'))==1
    m.release()
    assert len(m.called('adjustImageCharge'))==len(m.called('releaseCollisionBank'))==1
    record('resident-unlink-once',m)
    m=Replay(engine,symbols)
    m.ask()
    m.store(NODES+16,0)
    m.release()
    m.links()
    assert not m.called('cancelRead') and m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
    record('no-ticket-release',m)
    return dict(revision=n,matched=proofs,stock_only=draft,lifted_sha256=sha(engine.source),cases=records,
                method='Stock lifted code with explicit guest memory. Hooked service outcomes, no live game evidence.',
                instrumented=sorted(set(k for row in records for k in row['hooks'])))

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    result=replay(a.revision)
    target=ROOT_FAMILY/f'queue-{a.revision:04d}.json'
    if a.write and not target.exists():dump(target,result)
    assert read(target)==result
    print(len(result['cases']),'cases,',len(result['matched']),'critical matches,',len(result['instrumented']),'hooked services')
