"""World slot geometry and lifecycle on the US instruction lift, with explicit boundaries."""
from packed_checks import Guest,Program,bits,fp
from families import *
from stock_vm import fl
from itertools import product
import sys

W=0x08bd4000
TABLE=0x08bd8000
MODE=0x08bd8900
POINT=0x08bd8940
RULE=0x08bd89c0
ROWS=0x08be1000
RESOURCES=0x08be0400
RING=0x08c20000
LISTENER=0x08bd9000
HANDLES=LISTENER+0x40
VERTEX=0x08c00000
REGION=0x08c50000
SCRATCH=REGION+0x3b6000
BASE_POOL=0x09100000
TEMP=0x09400000
SIZE=774000
CAPACITY=8192
PRIMARY,OUTGOING,INCOMING=[W+40+160*j for j in range(3)]
ALT,GROUP_OUT,GROUP_IN=[W+0x208+20*j for j in range(3)]
SLOTS=[PRIMARY,ALT,OUTGOING,GROUP_OUT,INCOMING,GROUP_IN]
CALLBACK=0x08957710
NOTIFY=0x08b6bcd0
VTABLE=0x08ba5c48

class Scene(Guest):
    def __init__(self,program,symbols,ref,large=False):
        super().__init__(program,0x08ba0000,0xa80000 if large else 0xc0000)
        self.r[28]=BASE+ref.gp
        self.symbols=symbols
        self.events=[]
        self.ids={}
        self.copies=[]
        self.closed=[]
        self.clicks=0
        self.stage=0
        self.ready=False
        self.fast=False
        self.store(symbols['service_08bb345c'],MODE)
        self.store(symbols['collisionArea'],1)
        self.sh=symbols['sceneHeap']
        # Bind the original listener's two pointers in their data sections.
        for sec,addr,target,kind in [('.data',VTABLE+12,NOTIFY,2),('.sdata',symbols['slotCallbackCode'],CALLBACK,0x102)]:
            pos=addr-BASE-ref.byname[sec].addr
            assert word(ref.data(sec),pos-4)==0 and word(ref.data(sec),pos)+BASE==target
            assert [kind]==[k for p,k in ref.rel[sec] if p==addr-BASE]
            self.store(addr,target)
        def hook(name,count,fn,point=None):
            pc=point or symbols[name]
            assert pc not in self.hooks
            self.ids[pc]=name
            def wrapped(vm):
                args=vm.r[4:4+count]
                self.events.append([name,*args])
                vm.r[2]=(fn(*args) or 0)&0xffffffff
            self.hooks[pc]=wrapped
        hook('initArray',4,self.initialize)
        hook('reserveObject',1,self.reserve)
        hook('reserveArray',1,self.vertices)
        hook('allocateImage',2,self.allocate)
        hook('releaseImage',2,self.release)
        hook('copyImage',3,self.copy)
        hook('fillBytes',3,self.fill)
        hook('scratch-provider',0,lambda:TEMP,0x08b7326c)
        hook('newEventFlag',4,lambda *args:0xf1)
        hook('newSemaphore',5,lambda *args:0xf2)
        hook('activateSceneHeap',2,self.activate)
        hook('streamArea',3,self.stream)
        hook('pollBits',4,self.poll)
        hook('requestCell',3,self.request)
        hook('cellReady',3,lambda w,x,y:int(self.ready))
        hook('promoteSector',1,self.promote)
        hook('groupReady',3,lambda w,x,y:int(self.fast))
        hook('syncImages',0,lambda:0)
        hook('worldMarker',1,lambda w:0)
        hook('clearBits',2,lambda ev,what:0)
    def initialize(self,p,count,stride,cb):
        assert (p,count,stride,cb) in [(PRIMARY,3,160,0x089550a0),(ALT,3,20,0x08955084),
                                     (W+0x5d0,32,208,0x08955050)]
        self.put(p,bytes(count*stride))
        for i in range(count):
            if count==3:self.store(p+i*stride+8,-1)
    def reserve(self,size):
        assert size==20
        return LISTENER
    def vertices(self,size):
        assert size==0x3000
        return VERTEX
    def allocate(self,heap,n):
        if heap==self.symbols['mainHeap']:
            assert n==4665200
            return REGION
        assert heap==self.sh
        if n==SIZE*4:return BASE_POOL
        assert n==CAPACITY*4
        return RING
    def activate(self,heap,value):
        assert heap==self.sh and value==0
        self.store(self.sh+0x12d,1,1)
    def copy(self,dest,source,count):
        assert count==SIZE
        self.copies.append([dest,source,count])
        self.put(dest,self.get(source,count))
        return dest
    def fill(self,p,value,count):
        assert not value
        assert (p,count) in ((TEMP,SIZE),(RING,CAPACITY*4))
        self.put(p,bytes(count))
        return p
    def release(self,heap,p):
        assert heap==self.sh and p not in self.closed and p
        self.closed.append(p)
    def stream(self,w,area,wait):
        assert w==W and area==self.load(self.symbols['collisionArea']) and wait==0
        self.store(W+20,area)
    def poll(self,ev,mask,mode,dst):
        assert ev==0xf1 and mask==4 and mode==1
        self.store(dst,0)
        return 0x800201af
    def request(self,w,x,y):
        assert w==W
        self.clicks+=1
        if self.clicks<=self.stage:return 0
        self.ready=True
        self.store(INCOMING+8,x)
        self.store(INCOMING+12,y)
        self.store(INCOMING+24,1,1)
        return 1
    def promote(self,w):
        assert w==W
        if self.fast:
            a,b=self.load(W+0x244),self.load(W+0x24c)
            self.store(W+0x244,b)
            self.store(W+0x24c,a)
    def invoke(self,name,*args):
        return self.run(self.symbols[name],*args,budget=15000)
    def calls(self,name):
        return [r[1:] for r in self.events if r[0]==name]
    def init_world(self,active):
        self.put(W-8,b'\xa6'*(0x2e00+16))
        self.store(self.sh+0x12d,active,1)
        for j,value in enumerate((HANDLES,HANDLES,HANDLES+8)):self.store(self.sh+0x130+4*j,value)
        self.put(RING-4,b'\xee'*(CAPACITY*4+8))
        assert self.invoke('constructWorld',W)==W
        assert self.get(W-8,8)==self.get(W+0x2e00,8)==b'\xa6'*8
        assert self.load(W+4)==self.symbols['vtable_08ba956c']
        assert [self.load(W+0x244+4*j) for j in range(6)]==SLOTS
        assert [self.load(W+p) for p in (12,16,24,28,0x25c,0x260,0x274,0x40c,0x1fd0)]==[0]*9
        assert self.load(W+0x5b4)==CAPACITY
        assert self.get(W+0x410,400)==bytes(400)
        assert self.get(W+0x2de4,16)==b'\xff'*16
        assert self.load(W+0x2df4)==VERTEX
        assert self.get(W+0x2df8,8)==b'\xa6'*8
        assert self.load(self.sh+0x134)==HANDLES+4 and self.load(HANDLES)==LISTENER
        assert [self.load(LISTENER+i*4) for i in range(5)]==[1,VTABLE,0,CALLBACK,W]
        assert (CALLBACK in self.visited)==(NOTIFY in self.visited)==bool(active)
        for _ in range(2):self.invoke('allocateWorldRegion',W)
        assert self.load(W+16)==4665200
        assert [self.load(W+k) for k in (28,32,ALT+16-W)]==[REGION,SCRATCH,SCRATCH]
        assert SCRATCH+SIZE==REGION+4665200
        assert self.calls('newEventFlag')==[[self.symbols['streamEventName'],0x200,0,0]]
        assert self.calls('newSemaphore')==[[self.symbols['streamSemaphoreName'],0,1,1,0]]
        assert len(self.calls('activateSceneHeap'))==int(not active)
        if not active:
            # The activation hook records the status only. Deliver the notification separately.
            self.run(NOTIFY,LISTENER,0)
        assert self.load(W+36)==BASE_POOL
        assert [self.load(p+16) for p in [PRIMARY,OUTGOING,INCOMING,GROUP_OUT]]==[BASE_POOL+j*SIZE for j in range(4)]
        assert self.load(GROUP_IN+16)==0
        assert self.load(W+0x5a0)==RING and self.get(W+0x5a4,16)==bytes(16)
        assert self.get(RING-4,CAPACITY*4+8)==b'\xee'*4+bytes(4*CAPACITY)+b'\xee'*4
    def grid(self,narrow=False):
        self.store(W+20,1)
        self.store(W+24,TABLE)
        self.store(TABLE,RESOURCES)
        p=ROWS
        for y in range(37):
            start=(y%3 if narrow else 0)
            self.store(TABLE+4+8*y,p)
            self.store(TABLE+8+8*y,start)
            p+=32*((7+y%2) if narrow else 40)
        self.store(W+0x268,0xf1)
        self.store(W+0x26c,0xf2)
        self.store(W+0x5a0,RING)
        self.store(W+0x5b4,CAPACITY)
        self.clean()
    def clean(self):
        for j,slot in enumerate(SLOTS):
            self.store(W+0x244+4*j,slot)
            self.store(slot+8,-1)
            self.store(slot+12,-1)
            self.store(slot,0)
            self.store(slot+4,0)
            self.store(slot+16,0)
            if j%2==0:self.store(slot+24,0,1)
        self.store(W+0x25c,0)
        self.store(W+0x274,0)
        self.events=[]
        self.ready=self.fast=False
        self.stage=self.clicks=0
    def centre(self,x,y,z=58,mode=2,area=1):
        self.store(self.symbols['collisionArea'],area)
        self.store(MODE+28,mode)
        self.store(self.symbols['sceneCamera']+56,bits(z))
        self.store(POINT+12,0xca110bad)
        self.f[12]=bits(x)
        self.f[13]=bits(y)
        self.invoke('sectorCentre',POINT)
        assert self.load(POINT+12)==0xca110bad
        actual=[fl(self.load(POINT+i*4)) for i in range(3)]
        expected=[(x+0.5-(int(y)&1)*0.5)*125-2400,(y+0.5)*108.25-2000,
                  -230 if area==3 else int(fp(fp(z)+16))&~31 if mode==2 else 0]
        assert actual==expected,(actual,expected)
        return actual
    def update(self):
        self.invoke('updateSceneArea',W,POINT)
        return self.calls('cellReady')
    def coords(self,x,y):
        self.store(POINT,bits(x))
        self.store(POINT+4,bits(y))
    def row_pair(self,x,y):
        self.clean()
        self.centre(x,y)
        # A negative half-cell truncates to zero, including column -1 at centre.
        expected_x=int(x+0.5)
        result=self.update()
        if result:
            assert result==[[W,expected_x,y],[W,expected_x,y]]
            assert self.calls('requestCell')==[[W,expected_x,y]]
            assert self.calls('promoteSector')==[[W]]
            assert [self.load(W+0x24c),self.load(W+0x254)]==[INCOMING,OUTGOING]
            return True
        assert not self.events
        return False

def grid_checks(m):
    m.grid()
    centres=[]
    for mode,z,area,y in product((1,2,3),(-49,-48.5,-48,-17,-16.5,-16,-15.5,15,16,16.25,47.5,48),(1,3),(0,1)):
        xyz=m.centre(4,y,z,mode,area)
        centres.append([mode,z,area,y,xyz])
    count=0
    for y,x in product(range(36),range(40)):
        assert m.row_pair(x,y)
        count+=1
    m.grid(True)
    narrow=[]
    for y in range(36):
        start=y%3
        end=start+7+y%2
        for x in range(-2,13):
            result=m.row_pair(x,y)
            assert result==(start<=int(x+.5)<end),(x,y,start,end,result)
            narrow.append([x,y,result])
    m.grid()
    edges=[]
    def coordinate(x,y):
        # Repeat the guest's single-precision sub, mul, add and signed truncation.
        row=int(fp(fp(fp(y)+2000)*fp(1/108.25)))
        column=int(fp(fp(fp(fp(x)+2400)*fp(1/125))+(row&1)*.5))
        return column,row
    def check_point(x,y,axis,nominal):
        m.clean()
        m.coords(x,y)
        a,b=coordinate(x,y)
        result=m.update()
        if 0<=b<36 and 0<=a<40:
            assert result==[[W,a,b],[W,a,b]],(x,y,a,b,result)
        else:assert not result and not m.events
        edges.append([axis,nominal,hx(bits(x)),hx(bits(y)),a,b,bool(result)])
    for y in (-2,-1,0,1,2,3,7,9,16,18,24,32,35,36,37):
        pos=y*108.25-2000
        for delta in (-1,0,1):
            check_point(-2100,fl(bits(pos)+delta),'y',y)
    for row in (0,1,34,35):
        for x in (-2,-1,0,1,2,4,8,16,20,24,32,39,40,41):
            pos=(x-(row&1)*.5)*125-2400
            for delta in (-1,0,1):
                check_point(fl(bits(pos)+delta),(row+.5)*108.25-2000,'x',x)
    check_point(-2401,-2001,'both',0)
    assert edges[-1][-3:]==[0,0,True]
    return dict(centres=centres,roundtrips=count,trimmed_rows=narrow,edge_positions=edges)

def transfer(m,active,index,secondary):
    m.init_world(active)
    m.store(W+24,TABLE)
    m.store(TABLE,RESOURCES)
    m.store(TABLE+0x12c,3)
    for i in range(4):
        for j,value in enumerate((0x1200+i,0x2200+i,0x3200+i)):
            m.store(RESOURCES+12*i+4*j,value)
    m.store(PRIMARY+8,index)
    if secondary:
        m.store(W+0x248,GROUP_OUT);m.store(W+0x250,ALT)
        m.store(GROUP_OUT+8,4)
    else:
        m.store(ALT+8,5)
    main=b'\x37'*SIZE
    other=b'\x4d'*SIZE
    m.put(BASE_POOL,main)
    m.put(BASE_POOL+3*SIZE,other)
    m.put(SCRATCH,b'\x78'*SIZE)
    m.put(TEMP-4,b'\xcc'*(SIZE+8))
    m.run(NOTIFY,LISTENER,2)
    assert m.get(TEMP,SIZE)==main
    assert m.get(SCRATCH,SIZE)==(other if secondary else b'\x78'*SIZE)
    assert all(m.load(p+8)==0xffffffff and not m.load(p,1) for p in (OUTGOING,INCOMING,GROUP_IN,m.load(W+0x250)))
    for i in range(4):
        assert [m.load(RESOURCES+12*i+j*4) for j in range(3)]==[0x1200+i,0 if i<3 else 0x2203,0x3200+i]
    m.put(BASE_POOL,b'\x81'*SIZE)
    m.put(BASE_POOL+3*SIZE,b'\x91'*SIZE)
    m.run(NOTIFY,LISTENER,3)
    assert m.get(BASE_POOL,SIZE)==(main if index>0 else b'\x81'*SIZE)
    assert m.get(TEMP,SIZE)==(bytes(SIZE) if index>0 else main)
    assert m.get(TEMP-4,4)==m.get(TEMP+SIZE,4)==b'\xcc'*4
    assert m.get(BASE_POOL+3*SIZE,SIZE)==(other if secondary else b'\x91'*SIZE)
    assert m.copies==([[TEMP,BASE_POOL,SIZE]]+
                     ([[SCRATCH,BASE_POOL+3*SIZE,SIZE],[BASE_POOL+3*SIZE,SCRATCH,SIZE]] if secondary else [])+
                     ([[BASE_POOL,TEMP,SIZE]] if index>0 else []))
    assert m.get(RING-4,CAPACITY*4+8)==b'\xee'*4+bytes(4*CAPACITY)+b'\xee'*4
    return dict(initial_active=active,column=index,separate_alternate=secondary,copies=m.copies,
                allocations=m.calls('allocateImage'),restored=index>0,handlers=m.events)

def ownership(m,start,change,alternate,missing):
    m.grid()
    for pos in (0x5a4,0x5a8,0x5ac,0x5b0):m.store(W+pos,start)
    # The outgoing directory names two logical sources. Only rows with
    # matching codes may be taken off the resource table.
    group=RESOURCES+0x100
    items=group+0x100
    other=items+0x100
    remote=other+0x100
    m.store(OUTGOING,1,1);m.store(OUTGOING+28,2)
    m.store(OUTGOING+32,0);m.store(OUTGOING+36,group)
    m.store(group,items);m.store(group+4,2,2)
    for i in range(2):
        m.store(items+8*i,i)
        m.store(items+8*i+4,0x101+i)
    if alternate:
        m.store(GROUP_OUT,1,1);m.store(GROUP_OUT+16,other)
        m.store(other+32,2);m.store(other+36,remote)
        for i in range(2):
            m.store(remote+8*i,2+i,2);m.store(remote+8*i+4,0x103+i)
    ptr=[0x08bf2000,0x08bf4000,0x08bf6000,0x08bf8000]
    if missing:ptr[1]=ptr[3]=0
    tags=[0x101,0x102,0x103,0x104]
    if change:tags[0]=0x201;tags[2]=0x203
    for i in range(4):
        for j,value in enumerate((tags[i],ptr[i],0x40+i)):m.store(RESOURCES+12*i+j*4,value)
    m.store(W+0x260,1)
    m.invoke('retireSlots',W)
    assert not m.load(W+0x260) and not m.load(OUTGOING,1) and not m.load(GROUP_OUT,1)
    queued=[]
    for i in range(4):
        retired=(i<2 or alternate) and tags[i]==0x101+i
        if retired and (ptr[i] or i>=2):queued.append(ptr[i])
        expect=[0,0,0x40+i] if retired else [tags[i],ptr[i],0x40+i]
        assert [m.load(RESOURCES+12*i+4*j) for j in range(3)]==expect
    end=(start+len(queued))&(CAPACITY-1)
    assert m.load(W+0x5b0)==end
    positions=[RING+4*((start+j)&(CAPACITY-1)) for j in range(len(queued))]
    assert [m.load(p) for p in positions]==queued
    m.invoke('retireSlots',W)
    assert m.load(W+0x5b0)==end
    m.store(W+0x260,1)
    m.invoke('flushWindow',W)
    assert [m.load(W+i) for i in (0x5a4,0x5a8,0x5ac)]==[start]*3 and not m.closed
    m.store(W+0x260,0)
    for k in range(1,4):
        m.invoke('flushWindow',W)
        assert [m.load(W+i) for i in (0x5a4,0x5a8,0x5ac)]==[start]*(3-k)+[end]*k
        assert m.closed==([] if k<3 else [p for p in queued if p])
    assert all(not m.load(p) for p in positions)
    m.invoke('drainWindows',W)
    assert m.closed==[p for p in queued if p]
    return dict(start=start,changed=change,alternate=alternate,missing=missing,queued=queued,
                end=end,freed=m.closed)
def control_paths(m):
    m.grid()
    records=[]
    for x,y in ((1,1),(3,2),(4,9),(34,31),(39,35)):
        m.clean()
        m.centre(x,y)
        m.store(OUTGOING+8,x);m.store(OUTGOING+12,y)
        m.store(OUTGOING+24,1,1)
        m.fast=True
        m.update()
        assert m.calls('groupReady')==[[W,x//3,y//3]] and m.calls('promoteSector')==[[W]]
        assert m.load(W+0x244)==OUTGOING and not m.calls('requestCell')
        records.append(dict(path='outgoing-ready',x=x,y=y,events=m.events))
        m.clean()
        m.store(W+0x25c,RULE)
        m.store(RULE,x,1);m.store(RULE+1,y,1)
        m.coords(-3000,3500)
        m.stage=2
        for p in SLOTS:m.store(p+4,7)
        m.update()
        assert m.calls('requestCell')==[[W,x,y]]*3
        assert len(m.calls('syncImages'))==2
        assert [m.load(p+4) for p in SLOTS]==[1]*6
        records.append(dict(path='override-after-two-drains',x=x,y=y,events=m.events))
        m.clean()
        m.store(W+20,2)
        m.centre(x,y)
        m.store(PRIMARY+8,x);m.store(PRIMARY+12,y);m.store(PRIMARY+24,1,1)
        m.update()
        assert m.events==[['streamArea',W,1,0]]
        records.append(dict(path='area-with-primary-ready',x=x,y=y,events=m.events))
    return records

def replay(n):
    path=OUT/f'build-{n:04d}'
    symbols={k:int(p,16) for k,p in read(path/'symbols.json').items()}
    targets=verified(n)
    ref=Reference()
    engine=Program()
    visited=set()
    used=set()
    def note(m):
        visited.update(m.visited)
        used.update(m.ids[p] for p in m.external)
    m=Scene(engine,symbols,ref)
    grid=grid_checks(m)
    controls=control_paths(m)
    note(m)
    transfers=[]
    for args in product((False,True),(-1,0,1,39),(False,True)):
        m=Scene(engine,symbols,ref,True)
        transfers.append(transfer(m,*args))
        note(m)
    owners=[]
    for args in product((0,5,8190,8191),(0,1),(0,1),(0,1)):
        m=Scene(engine,symbols,ref)
        owners.append(ownership(m,*args))
        note(m)
    functions=set();covered=set()
    for pc,entry in registry().items():
        for span in entry['ranges'].split():
            a,b=(int(x,16) for x in span.split('-'))
            ins={v for v in visited if a<=v<b}
            if ins:functions.add(pc);covered.update(ins)
    assert covered==visited
    assert functions-targets.keys() <= {CALLBACK,NOTIFY,0x08b6bca0}
    observed={hx(p):targets[p]['stock_sha256'] for p in sorted(functions) if p in targets}
    unknown=[hx(p) for p in sorted(functions) if p not in targets]
    return dict(revision=n,matched=observed,stock_only=unknown,lifted_sha256=sha(engine.source),
                geometry=grid,controls=controls,transfers=transfers,retirement=owners,hooks=sorted(used),
                scope='Offline lifted US instructions. Synthetic tables, memory and event providers. No actual gameplay, heap budget or physical performance inference.')

if __name__=='__main__':
    n=int(sys.argv[1])
    data=replay(n)
    path=ROOT_FAMILY/f'world-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['matched']),'whole matches',data['stock_only'],'stock only',len(data['hooks']),'external hooks')
    g=data['geometry']
    print(g['roundtrips'],'centres',len(g['trimmed_rows']),'row checks',len(g['edge_positions']),'edge points',
          len(data['transfers']),'heap cycles',len(data['retirement']),'retirement cases',len(data['controls']),'control paths')
