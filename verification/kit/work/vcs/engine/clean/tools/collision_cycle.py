"""Offline sector request through collision installation and full bank release.
Keep the explicitly hooked services separate from the executed stock routines.
"""
from queue_checks import *
import struct

POOL=MAN+0x800
BANK=POOL+0x80
INDEX=POOL+0x180
MODELS=POOL+0x200
MODEL=POOL+0x300
ROWS=IMAGE+64
SHAPE=IMAGE+256
COL2=0x636f6c32
MDL=0x006d646c
ANIM=0x616e696d

class Lifecycle(Replay):
    def __init__(self,program,symbols):
        super().__init__(program,symbols)
        for k in ('installImage','adjustImageCharge','releaseCollisionBank'):
            addr=symbols[k]
            del self.hooks[addr],self.hook_names[addr]
        self.store(symbols['collisionPool'],POOL)
        self.store(POOL,BANK);self.store(POOL+4,INDEX);self.store(POOL+8,1)
        self.store(symbols['models'],MODELS);self.store(symbols['modelCount'],3)
        for i in range(3):self.store(MODELS+i*4,MODEL+64*i)
        self.store(MODEL+2*64+20,SHAPE+256);self.store(SHAPE+256+55,1,1)
        self.store(MAN+4,32768)
        self.closed=[]
        def record(n,count,fn):
            addr=symbols[n]
            self.hook_names[addr]=n
            def external(m):
                args=m.r[4:4+count]
                self.calls.append([n,*args])
                self.r[2]=(fn(*args) or 0)&0xffffffff
            self.hooks[addr]=external
        def open_area(out,image,mode):
            assert image==IMAGE and not mode
            assert self.load(out)==self.load(image)==COL2 and not self.load(out+4)
            return ROWS
        def clear_shapes(p):
            assert self.load(BANK+4,1)==0
            assert [self.load(MODEL+64*i+20) for i in range(2)]==[SHAPE,SHAPE+96]
            self.closed.append(p)
        record('openArea',3,open_area)
        record('clearShapes',1,clear_shapes)
        record('trimImage',4,lambda h,p,b,move:p)
    def header(self,tag=COL2,length=1024,offset=0x300,count=4):
        for j,k in enumerate([tag^0x55555555,-1,length,1024,offset,count]):self.store(IMAGE+4*j,k)
        for j in range(2):
            self.store(ROWS+j*8,j);self.store(ROWS+j*8+4,SHAPE+96*j)
            self.store(SHAPE+j*96+55,0xee,1)
        self.store(ROWS+16,-1)
    def invoke(self,name,*args):
        return self.run(self.symbols[name],*args,budget=250000)

def check(n):
    path=OUT/f'build-{n:04d}'
    symbols={k:int(p,16) for k,p in read(path/'symbols.json').items()}
    identify_destructor(symbols)
    targets=verified(n)
    names='requestImage releaseArchiveImage makePending processImages entryAt requestDependencies dependenciesReady reserveImageSpace installImage receiveCollision decodeCollision installCollisionBank releaseCollisionBank adjustImageCharge'.split()
    proofs={k:targets[symbols[k]]['stock_sha256'] for k in names}
    engine=Program();cases=[]
    def record(label,m):
        cases.append(dict(case=label,calls=m.calls,writes=m.writes,visited=sorted(hx(k) for k in m.visited),
                          hooks=sorted(m.hook_names[k] for k in m.external)))
    for urgent in (False,True):
        for flags in (0,1,2,0x20,0x80):
            m=Lifecycle(engine,symbols)
            m.ask(KEY,flags);m.header()
            if urgent and not(flags&0x20):
                assert m.step_queue(0,1)==0
                m.links(NODES);m.pending()
            assert m.step_queue(int(urgent))==1
            m.links()
            assert m.load(IMAGE)==COL2 and m.load(IMAGE+4)==KEY
            assert m.load(STATUS,1)==1 and m.load(MAN+4)==32768+4096
            assert m.load(BANK+4,1)==1 and m.load(BANK+68)==IMAGE
            assert m.load(IDLE)==m.load(IDLE+4)==(IDLE if flags&1 else ENT+20*KEY)
            assert m.called('trimImage')==[[symbols['collisionHeap'],IMAGE,1024,0]]
            assert m.called('setMovable')==[[symbols['collisionHeap'],IMAGE,i] for i in (1,0,1)]
            for j in range(2):
                assert m.load(MODEL+64*j+18,1)==1 and m.load(MODEL+64*j+20)==SHAPE+96*j
                assert not m.load(SHAPE+96*j+55,1)
            assert m.called('retainField')==[[NODES+12,0,1],[BANK+68,1,1],[MODEL+20,1,1],[MODEL+84,1,1]]
            assert not m.called('releaseImage') and m.called('forgetField')==[[NODES+12,0]]
            m.release()
            assert not m.load(STATUS,1) and m.load(MAN+4)==32768 and m.load(IDLE)==m.load(IDLE+4)==IDLE
            assert not m.load(BANK+4,1) and not m.load(BANK+68)
            assert m.closed==[SHAPE,SHAPE+96]
            assert m.called('forgetField')==[[NODES+12,0],[MODEL+20,1],[MODEL+84,1],[BANK+68,1]]
            for j in range(2):
                assert not m.load(MODEL+64*j+18,1) and m.load(MODEL+64*j+20)==symbols['defaultCollision']
            assert m.load(MODEL+148)==SHAPE+256
            m.release()
            assert m.load(MAN+4)==32768 and m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
            record(f'full-{flags:02x}-block-{int(urgent)}',m)
    for label,options in [('tag',dict(tag=MDL)),('large',dict(length=4097)),('offset',dict(offset=4097)),
                          ('pointer_table',dict(offset=4092,count=2))]:
        m=Lifecycle(engine,symbols)
        m.ask();m.header(**options)
        assert not m.step_queue()
        assert not m.called('openArea') and not m.called('trimImage')
        assert not m.load(BANK+4,1) and not m.load(BANK+68) and m.load(MAN+4)==32768
        m.links(NODES+32);m.pending(NODES+32,image=IMAGE+4096,ticket=TICKET+1)
        assert m.called('releaseImage')==[[symbols['collisionHeap'],IMAGE]]
        record(label,m)
    return dict(revision=n,matched=proofs,lifted_sha256=sha(engine.source),cases=cases,
        method='Stock lifted code with controlled I/O, allocator, field tracking, directory and shape cleanup services.',
        drop_pending_matched=symbols['dropPending'] in targets,
        instrumented=sorted(set(k for row in cases for k in row['hooks'])))

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    result=check(a.revision)
    target=ROOT_FAMILY/f'collision-cycle-{a.revision:04d}.json'
    if a.write and not target.exists():dump(target,result)
    assert read(target)==result
    print(len(result['cases']),'cases,',len(result['matched']),'critical matches,',len(result['instrumented']),'hooked services')
