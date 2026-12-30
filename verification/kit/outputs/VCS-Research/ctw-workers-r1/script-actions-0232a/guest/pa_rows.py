"""Script dispatch tests for a cleared action, a task with a peer and a byte argument.

The collector, handle resolver and four actions are observed service boundaries. The test
models their replies and, in selected cases, adversarial changes to the caller's data.
It checks the handlers' reads, writes and ordering without claiming service internals.
The primary actor is live. A secondary handle may resolve to another actor, self or null.
"""
import functools, struct, sys
from pa_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
                       RESEARCH,checked,canonical,sha,hx,word,JOBS,FIXED)
MASK=0xffffffff
LOAD,ENTRY=BASE,0x08840000
PARAM=LOAD+0x300
REGISTERS=(31,29,28,30,*range(16,24))
FPRS=(12,13,*range(20,32))
PRESERVED=FPRS[2:]
COPY={}


def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
def value(x):return struct.unpack('<f',struct.pack('<I',x&MASK))[0]
def single(v):return value(bits(v))
def put(buf,off,*values):
    assert off%4==0 and 0<=off<=len(buf)-4*len(values)
    struct.pack_into('<'+'I'*len(values),buf,off,*(v&MASK for v in values))


CHALLENGES=('ok','answer','saved','sp','gp','resume','first','middle','last','frame','seen','cursor','script','float','stack','guard','effect')
PREFIX='pa'
UNIT='script_actions'
ABOUT="""Script dispatch tests for a cleared action, a task with a peer and a byte argument.

The collector, handle resolver and four actions are observed service boundaries. The test
models their replies and, in selected cases, adversarial changes to the caller's data.
It checks the handlers' reads, writes and ordering without claiming service internals.
The primary actor is live. A secondary handle may resolve to another actor, self or null.
"""
CONTROLS='Checkpoint 0232 clones03/script_gp.cpp and handles/pool.hpp. Two actor slots with stride 0xd10. No invalid primary handles.'
TAG=0x5e6a1001
SERVICE=dict(collectParameters_0886589c=['ptr','ptr','s32','ptr'],
             resolveHandle_08b65c68=['ptr','s32'],clearTarget_08ac7c60=['ptr'],
             assignTask_08acd698=['ptr','s32','nullable'],applyParam_08ac5410=['ptr','s32'],
             func_08991514=['u8'])
REAL={}
POOL=0x08badef8
PARAMETERS=0x08bc7408
# The lifted absolute parameter address and its two indexed loads move together.
# The pool is addressed through the caller's already relocated GP.
DERIVED=(PARAMETERS+4,PARAMETERS+8)
GLOBAL_WORDS=[POOL,*range(PARAMETERS,PARAMETERS+32*4,4)]
CAPACITY=5
LENGTH,SP,DATA=0x2800,0x2700,0x800
AREA,LIMIT=0x08c00000,0x08f00000
THUNK=0x08880000
WRAPPERS=THUNK+0x8000
ARGS=dict(assignAction_08807fb0=['ptr'],assignPeerTask_08808a30=['ptr'],dispatchByte_088867a0=['ptr'])
RETURNS={name:'s32' for name in ARGS}
CONTRACT=dict(replies=dict(resolveHandle_08b65c68='nullable'),
              edits=dict(collectParameters_0886589c=[2,5],resolveHandle_08b65c68=[0,2],
                         clearTarget_08ac7c60=[0,2],assignTask_08acd698=[0,2],
                         applyParam_08ac5410=[0,1],func_08991514=[0,0]))


FRAMES={
    'assignAction_08807fb0':(16, ((16, 0), (31, 4))),
    'assignPeerTask_08808a30':(16, ((16, 0), (17, 4), (31, 8))),
    'dispatchByte_088867a0':(16, ((16, 0), (31, 4))),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


DEPTHS={name:FRAMES[name][0] for name in ARGS}
THREAD=0x20
OLD_POOL,FIRST_POOL,SECOND_POOL=0x60,0x80,0xa0
STATUS,ACTORS,STRIDE=0xc0,0x100,0xd10
FLAGS,ACTION,ARGUMENT=0x1cc,0x280,0x2a8
assert DATA+ACTORS+2*STRIDE+16<SP-16


def collect(c,thread,count):
    p=c.sym('scriptParameters_08bc7408')
    g=c.sym('objectPool_08badef8')
    assert p==PARAMETERS+c.shift and g==POOL+c.shift==c.reg[28]-0x3e68
    assert len(c.collected)==count
    edits=[(thread+16,c.new_cursor)]
    edits.extend((p+4*i,v) for i,v in enumerate(c.collected))
    if c.change_pool:
        edits.append((g,c.data(FIRST_POOL)))
    c.call('collectParameters_0886589c',thread,thread+16,count,p,
           watch=[thread+16,p,p+4,p+8],edits=edits)
    return p,g


def clear_flag(c,actor):
    c.store(actor+FLAGS,c.load(actor+FLAGS) & ~0x100)


def action(c,thread):
    p,g=collect(c,thread,1)
    actor=c.call('resolveHandle_08b65c68',c.load(g),c.load(p),reply=c.actor,
                 watch=[g,p,thread+16,c.actor+FLAGS])
    clear_flag(c,actor)
    # A service write to the action slot must be overwritten after this call.
    changed=[(actor+ACTION,0x11223344),(actor+FLAGS,0xe1070108)] if c.mutate else []
    c.call('clearTarget_08ac7c60',actor,watch=[actor+FLAGS,actor+ACTION,p,thread+16],edits=changed)
    c.store(actor+ACTION,0)
    return 0


def peer_task(c,thread):
    p,g=collect(c,thread,3)
    # Both the pool and the second handle must be reloaded for lookup two.
    changes=[(g,c.data(SECOND_POOL)),(p+4,c.resolved_handle)] if c.mutate else []
    actor=c.call('resolveHandle_08b65c68',c.load(g),c.load(p),at=0,reply=c.actor,
                 watch=[g,p,p+4,thread+16],edits=changes)
    second=[(actor+FLAGS,c.new_flags),(p+8,0x22446688)] if c.mutate else []
    target=c.call('resolveHandle_08b65c68',c.load(g),c.load(p+4),at=1,reply=c.peer,
                  watch=[g,p+4,actor+FLAGS,p+8],edits=second)
    clear_flag(c,actor)
    # Make the value passed to applyParam distinguishable from either earlier word.
    task=[(p+8,c.final_argument),(actor+ACTION,15)] if c.mutate else []
    c.call('assignTask_08acd698',actor,15,target,
           watch=[actor+FLAGS,actor+ACTION,p+8,thread+16],edits=task)
    argument=c.load(p+8)
    c.call('applyParam_08ac5410',actor,argument,
           watch=[actor+FLAGS,actor+ACTION,actor+ARGUMENT,p+8],
           edits=[(actor+ARGUMENT,argument)] if c.mutate else [])
    return 0


def dispatch_byte(c,thread):
    p,g=collect(c,thread,1)
    c.call('func_08991514',c.load(p)&255,watch=[p,thread+16,p+4,g])
    return 0


MODELS.update(assignAction_08807fb0=action,assignPeerTask_08808a30=peer_task,
              dispatchByte_088867a0=dispatch_byte)


def scene(words,primary=0,peer=None,flags=0,mutate=False,change_pool=False):
    def make(c):
        thread=c.data(THREAD)
        c.poke(thread,0xdddd0001,0xdddd0002,0xdddd0003,0xdddd0004,0x500+c.index*0x20,0xdddd0006)
        c.new_cursor=0x500+c.index*0x20+5*len(words)
        c.change_pool=change_pool
        c.mutate=mutate
        c.collected=words
        c.set('scriptParameters_08bc7408',0xdead0065)
        c.set('objectPool_08badef8',c.data(OLD_POOL if change_pool else FIRST_POOL))
        # All actor records and guard words live inside this row. Slots have different
        # generations and different initial values, exposing a swapped lookup or write.
        c.poke_bytes(c.data(STATUS),bytes((0x21,0x56)))
        for pool in (OLD_POOL,FIRST_POOL,SECOND_POOL):
            c.poke(c.data(pool),c.data(ACTORS),c.data(STATUS),2,0xffffffff)
        c.actor=c.data(ACTORS+primary*STRIDE)
        c.peer=0 if peer is None else c.data(ACTORS+peer*STRIDE)
        for i in range(2):
            obj=c.data(ACTORS+i*STRIDE)
            c.poke(obj+FLAGS-4,0x18181818,flags if i==primary else 0xc3b691f2,0x19191919)
            c.poke(obj+ACTION-4,0x20202020,0x12340120+i,0x21212121)
            c.poke(obj+ARGUMENT-4,0x22222222,4+i,0x23232323)
        if c.name!='dispatchByte_088867a0':
            assert words[0]==(0x21,0x156)[primary]
        if len(words)==3:
            c.resolved_handle=(0x21,0x156)[peer] if peer is not None else -1
            assert (words[1]!=c.resolved_handle)==mutate
            c.new_flags=flags^0xc00d0100
            c.final_argument=0x8010beef if peer is not None else 0
            if mutate:assert len({words[2],0x22446688,c.final_argument})==3
        return (thread,)
    return make


SCENES['assignAction_08807fb0']=[
    scene((0x21,),flags=0x100),
    scene((0x156,),primary=1,flags=0x55aa00ff,change_pool=True),
    scene((0x21,),flags=0xffffffff,mutate=True,change_pool=True),
    scene((0x156,),primary=1,flags=0,mutate=True),
]
SCENES['assignPeerTask_08808a30']=[
    scene((0x21,0x156,0x80000000),peer=1,flags=0xffffffff),
    scene((0x156,0x21,0x7fffffff),primary=1,peer=0,flags=0x80000080,change_pool=True),
    scene((0x21,-1,0),flags=0x100),
    scene((0x156,0x156,7),primary=1,peer=1,flags=0),
    scene((0x21,0x21,3),peer=1,flags=0,mutate=True,change_pool=True),
    scene((0x156,0x156,5),primary=1,peer=0,flags=0x80000101,mutate=True),
    scene((0x21,0x156,-4),flags=0x05000200,mutate=True,change_pool=True),
]
SCENES['dispatchByte_088867a0']=[
    scene((word,)) for word in (0,0x12345601,0x8000000f,0x12340010,0x100,0x80,-1)
]



PLAN=[(name,len(scenes))for name,scenes in SCENES.items()]
TRACE=0x80
SCRIPT=TRACE+64*CAPACITY
CURSOR=SCRIPT+128*CAPACITY
RESULT=CURSOR+0x20
GLOBALS=sorted({b for a in GLOBAL_WORDS for b in range((a&~3)-4,(a&~3)+8,4)})
GLOBAL_IN=RESULT+0x40
GLOBAL_OUT=GLOBAL_IN+4*len(GLOBALS)
FLOATS=(GLOBAL_OUT+4*len(GLOBALS)+15)&~15
FOUT=FLOATS+0x40
OWN=FOUT+0x40
assert OWN<=DATA<SP<LENGTH<=0x8000 and not SP%16 and not DATA%16
assert len(GLOBALS)*20+8<4096 and set(SERVICE)==set(BOUND)
WIDTH={k:len(v)for k,v in SERVICE.items()}
ID={key:TAG+i for i,key in enumerate(WIDTH)}
ROWS=sum(n for name,n in PLAN)
assert AREA+2*LENGTH*ROWS<=LIMIT and {name for name,n in PLAN}==set(TARGETS)


CALLS={}
for _owner,_seq in {**{k:JOBS[k]['relocs']for k in TARGETS},**FIXED}.items():
    for _at,_kind,_callee in _seq:
        if _kind==4:CALLS.setdefault((_owner,_callee),[]).append(_at)


class Case:
    """One call of one root. The group's model states every effect. The original code must reproduce it."""
    def __init__(self,base,n):
        assert base in BASES and 0<=n<ROWS
        self.index=n
        k=n
        for name,count in PLAN:
            if k<count:break
            k-=count
        self.name,self.variant=name,k
        self.shift=shift=base-BASE
        self.slot=slot=AREA+2*LENGTH*n
        self.root=TARGETS[name]+shift
        self.pc=WRAPPERS+n*0x80
        self.link=self.pc+4*len(FPRS)+8
        self.sp=slot+SP
        self.reg={r:(0x42c09090^(n<<9)^((r+1)*0x1010101))&MASK for r in (*range(4,12),*REGISTERS)}
        self.reg.update({29:self.sp,28:GP+shift,31:self.link})
        self.freg={r:0x3f000000+(i<<16)+n for i,r in enumerate(FPRS)}
        self.globals=[v+shift for v in GLOBALS]
        self.initial={v:(0xbad03115+0x21f31*j+0x8675*n)&MASK for j,v in enumerate(self.globals)}
        self.raw=bytearray(bytes((17*n+13*j+0x79)&255 for j in range(256))*(LENGTH//256))
        self.memory=self.after=None
        self.result=self.f0=None
        self.events,self.direct,self.inner,self.writes,self.order=[],[],[],[],[]
        self.reads=set()
        self.watch=[slot+DATA+4*j for j in range(4)]
        args=SCENES[name][k](self)
        for i,x in enumerate(args):
            if type(x) is float:self.freg[12+sum(type(y)is float for y in args[:i])]=bits(x)
        whole=[x&MASK for x in args if type(x) is not float]
        for i,x in enumerate(whole):self.reg[4+i]=x
        self.begin()
        # Callee-saved registers as the model knows them, updated by hold() before nested bodies.
        self.kept={**{r:self.reg[r]for r in (*range(16,24),30,31)},**{100+r:self.freg[r]for r in PRESERVED}}
        self.frame=self.sp
        self.owner=[]
        value=self.body(name,args)
        assert self.frame==self.sp and not self.owner
        kind=RETURNS[name]
        if kind=='f0':self.f0=bits(value)
        elif kind!='void':self.result=value&MASK
        else:assert value is None
        put(self.memory,GLOBAL_OUT,*self.after.values())
        self.original=bytes(self.raw)
        self.expected=self.memory
        assert len({self.wrong(x)for x in CHALLENGES[1:]})==len(CHALLENGES)-1,(name,k)

    # Input state. Only allowed before the first modeled step.
    def sym(self,name):return SYMBOLS[name]+self.shift
    def data(self,off=0):return self.slot+DATA+off
    def set(self,name,val,width=4):
        assert self.memory is None
        p=self.sym(name)
        a,lane=p&~3,8*(p&3)
        mask=((1<<8*width)-1)<<lane
        assert a in self.initial and not p%width
        self.initial[a]=(self.initial[a]&~mask)|((val<<lane)&mask)
    def poke(self,address,*values):
        assert self.memory is None and DATA<=address-self.slot<=SP
        put(self.raw,address-self.slot,*values)
    def poke_bytes(self,address,data):
        assert self.memory is None
        off=address-self.slot
        assert DATA<=off and off+len(data)<=SP
        self.raw[off:off+len(data)]=data
    def begin(self):
        if self.memory is None:
            put(self.raw,FLOATS,*self.freg.values())
            put(self.raw,GLOBAL_IN,*self.initial.values())
            self.memory=self.raw.copy()
            self.after=self.initial.copy()

    # Effects, in original order.
    def peek(self,p,width=4,signed=False):
        assert not p%width and width in (1,2,4)
        if p&~3 in self.after:raw=struct.pack('<I',self.after[p&~3])[p&3:][:width]
        else:
            assert self.slot<=p<=self.slot+LENGTH-width,hx(p)
            raw=self.memory[p-self.slot:p-self.slot+width]
        return int.from_bytes(raw,'little',signed=signed)
    def load(self,p,width=4,signed=False):
        p&=MASK
        self.reads.add((p,width))
        return self.peek(p,width,signed)
    def store(self,p,val,width=4):
        p&=MASK
        assert not p%width and width in (1,2,4)
        val&=(1<<8*width)-1
        self.writes.append([p,width,val])
        if p&~3 in self.after:
            lane=8*(p&3)
            mask=((1<<8*width)-1)<<lane
            self.after[p&~3]=(self.after[p&~3]&~mask)|(val<<lane)
        else:
            assert self.slot+DATA<=p<=self.slot+SP-width,hx(p)
            self.memory[p-self.slot:p-self.slot+width]=val.to_bytes(width,'little')
    def local(self,off):return self.frame+off
    def hold(self,**registers):
        """State which value a callee-saved register has here. Only its spill by a nested body can see it."""
        for k,x in registers.items():
            n=int(k[1:])
            self.kept[n+16 if k[0]=='s' else 30 if k=='r30' else 100+n]=bits(x) if type(x) is float else x&MASK
    def site(self,name,at):
        owner=self.owner[-1]
        spots=CALLS[owner,name]
        assert at is not None or len(spots)==1,(owner,name,'state the call site',len(spots))
        return SYMBOLS[owner]+self.shift+spots[at or 0]+8
    def body(self,name,args):
        """Prologue spills, the function's model and the release of its frame."""
        size,spills=FRAMES[name]
        self.frame-=size
        self.owner.append(name)
        for register,off in spills:self.store(self.frame+off,self.kept[register])
        value=MODELS[name](self,*args)
        self.owner.pop()
        self.frame+=size
        return value
    def run(self,name,*args,at=None):
        """A function of this group, or an authenticated original helper, that executes in the guest."""
        link=self.site(name,at)
        self.order.append(name)
        gpr=[x&MASK for x in args if type(x) is not float]
        fpr=[bits(x) for x in args if type(x) is float]
        (self.direct if name in DEPEND else self.inner).append([name,link,self.frame,self.reg[28],gpr,fpr])
        kept=self.kept.copy()
        self.kept[31]=link
        value=self.body(name,args)
        self.kept=kept
        return value
    def call(self,name,*args,at=None,reply=None,edits=(),watch=None):
        """A modeled service at its exact call site. The guest records arguments and four memory words."""
        self.order.append(name)
        j=len(self.events)
        watch=self.watch if watch is None else watch
        assert j<CAPACITY,(self.name,self.variant,'capacity')
        assert len(args)==WIDTH[name] and len(watch)==4 and len(edits)<=8,(name,args)
        if reply is None:reply=0x5e010000+self.index*0x100+j
        record=[ID[name],self.site(name,at),self.frame,self.reg[28],*[x&MASK for x in args]]
        seen=[[a,self.peek(a)] for a in watch]
        put(self.memory,TRACE+64*j,*record)
        put(self.memory,TRACE+64*j+48,*(v for a,v in seen))
        actions=[[a,v&MASK]for a,v in edits]
        script=[reply&MASK,*watch,*[x for item in actions for x in item]]
        script+=[0]*(32-len(script))
        put(self.raw,SCRIPT+128*j,*script)
        put(self.memory,SCRIPT+128*j,*script)
        self.events.append([name,record,seen,actions,reply&MASK])
        for a,v in actions:self.store(a,v)
        return I(reply&MASK)

    def ordinary(self,p):return not self.slot+SP-DEPTHS[self.name]<=p<self.slot+SP
    def wrong(self,kind):
        n=len(self.events)
        def event(j,lane):return TRACE+64*(j%n if n else 0)+4*lane
        def register(k):return RESULT+8+4*REGISTERS.index(k)
        # The last ordinary store, or the first data word where nothing may change.
        done=[w for w in self.writes if self.ordinary(w[0])]
        p=(done[-1][0] if done else self.slot+DATA)&~3
        effect=GLOBAL_OUT+4*self.globals.index(p) if p in self.after else p-self.slot
        return dict(answer=(RESULT if self.result is not None else RESULT+4 if self.f0 is not None else register(21),4),
            saved=(register(19),1),sp=(register(29),16),gp=(register(28),0x8000),resume=(RESULT+8,4),
            first=(event(0,0),1),middle=(event(n//2,0),2),last=(event(-1,1),8),frame=(event(1,2),0x10),
            seen=(event(-1,12),0x80),cursor=(CURSOR,64),script=(CURSOR+4,128),float=(FOUT,0x80000000),
            stack=(SP-8,4),guard=(SP+8,1),effect=(effect,0x100))[kind]

    def finish(self,ra,kind):
        self.resume=ra
        if self.result is not None:put(self.expected,RESULT,self.result)
        if self.f0 is not None:put(self.expected,RESULT+4,self.f0)
        put(self.expected,RESULT+8,*(ra if k==31 else self.reg[k] for k in REGISTERS))
        put(self.expected,FOUT,*(self.freg[k] for k in PRESERVED))
        put(self.expected,CURSOR,self.slot+TRACE+len(self.events)*64,
            self.slot+SCRIPT+len(self.events)*128)
        self.negative=self.xor=0
        if kind!='ok':
            pos,self.xor=self.wrong(kind)
            self.negative=self.slot+pos
            put(self.expected,pos,word(self.expected,pos)^self.xor)
        return dict(root=hx(self.root),name=self.name,case=self.index,entry=hx(self.pc),
                    frame=hx(self.sp),slot=hx(self.slot),return_to=hx(self.link),
                    args=[hx(self.reg[r]) for r in range(4,12)],events=self.events,
                    fargs=[hx(self.freg[r]) for r in (12,13)],answer=self.result,answer_float=self.f0,
                    input=sha(self.original),expected=sha(self.expected))


def cases(base):
    rows=[Case(base,i)for i in range(ROWS)]
    assert {row.name for row in rows}==set(TARGETS)
    assert {evt[0]for z in rows for evt in z.events}==set(BOUND),set(BOUND)-{evt[0]for z in rows for evt in z.events}
    assert {c[0]for z in rows for c in z.direct}==set(DEPEND)
    assert all(r.expected[SP:]==r.original[SP:]for r in rows)
    return rows


VM_DIR=ROOT/'work/vcs/engine/reconstructed'
checked(VM_DIR/'stock_vm.py','d15b4f445120a73ae5bd971075bd1d5d80691f94e52c197a81ee4c9d36a6b535')
sys.path.insert(0,str(VM_DIR))
import stock_vm as vm


@functools.lru_cache(maxsize=1)
def blocks():
    folder=RESEARCH/'whole-engine-r1/lifted'
    checked(folder/'offsets.json','70c6a5f3016d4401b55130f6d1a124716574cf155db747e7810af7b4f8116702')
    p=vm.Program()
    assert sha(p.source)=='d3232eff4b2205c503aeeea1ace601c7aced2d66540129e3fc755e2f0b8b2d04'
    return p


I=vm.I
BODIES={**{k:(v,JOBS[k]['size'])for k,v in TARGETS.items()},**{k:(start,size)for k,(start,size,_)in AUX.items()}}


class Traced(vm.Machine):
    """Runs the lifted original instructions. It never uses the expected steps to decide anything."""
    def __init__(self,row):
        super().__init__(self,row.slot,LENGTH)
        self.row=row
        self.mem[:]=row.original
        for k,v in row.reg.items():self.r[k]=v
        for k,v in row.freg.items():self.f[k]=v
        self.global_data=row.initial.copy()
        self.writes,self.calls,self.direct,self.inner,self.order=[],[],[],[],[]
        self.reads=set()
        self.helper={v:k for k,v in (*DEPEND.items(),*TARGETS.items())}
        self.services={v:k for k,v in BOUND.items()}
        self.frames=[]
    def rebase(self,x):
        # The lifted stream carries unshifted absolute literals. Only these exact addresses move.
        return x+self.row.shift if x in LITERALS or x in DERIVED else x
    def load(self,p,n=4,signed=False):
        p=self.rebase(p)
        self.reads.add((p,n))
        if p&~3 in self.global_data:
            assert n in (1,2,4) and p%n==0
            raw=self.global_data[p&~3].to_bytes(4,'little')
            return int.from_bytes(raw[p%4:p%4+n],'little',signed=signed)&MASK
        return super().load(p,n,signed)
    def store(self,p,x,n=4):
        p=self.rebase(p)
        self.save(p,self.rebase(x) if n==4 else x,n)
    def save(self,p,x,n):
        x&=(1<<(8*n))-1
        assert p%n==0
        self.writes.append([p,n,x])
        if p&~3 in self.global_data:
            a=p&~3
            data=bytearray(struct.pack('<I',self.global_data[a]))
            data[p-a:p-a+n]=x.to_bytes(n,'little')
            self.global_data[a]=word(data,0)
        else:
            super().store(p,x,n)
    def observe(self,name):
        row=self.row
        rec=[ID[name],self.r[31],self.r[29],self.r[28],*[self.rebase(x)for x in self.r[4:4+WIDTH[name]]]]
        offset=SCRIPT+128*len(self.calls)
        def item(j):return word(row.original,offset+j)
        seen=[]
        for j in range(4):
            addr=item(4+4*j)
            seen.append([addr,self.global_data[addr] if addr in self.global_data else word(self.mem,addr-row.slot)])
        edits=[]
        for j in range(8):
            addr,x=item(20+j*8),item(24+j*8)
            if addr:
                self.save(addr,x,4)
                edits.append([addr,x])
        self.r[2]=item(0)
        # A real callee may clobber every caller-saved register. Poison them.
        for r in (1,3,*range(4,16),24,25):self.r[r]=0xdead0000+r
        for r in (*range(0,12),*range(14,20)):self.f[r]=0x7fc0dead
        self.calls.append([name,rec,seen,edits,self.r[2]])
    def get(self,pc):
        row=self.row
        def block(machine):
            assert machine is self
            if pc in self.services:
                assert self.frames and self.frames[-1]==self.r[31]
                self.observe(self.services[pc])
                return self.frames.pop()-row.shift
            here=[k for k,(start,size)in BODIES.items()if start<=pc<start+size]
            assert len(here)==1,hx(pc)
            nxt=blocks().get(pc)(self)
            if nxt==row.link:
                assert not self.frames
                return 0xfffffff0
            if self.frames and nxt==self.frames[-1]:
                return self.frames.pop()-row.shift
            callee=self.helper.get(nxt)or self.services.get(nxt)
            if callee and self.r[31]-8-BODIES[here[0]][0] in CALLS.get((here[0],callee),()):
                assert pc+8<=self.r[31]<pc+0x800
                self.r[31]+=row.shift
                self.frames.append(self.r[31])
                self.order.append(callee)
                if nxt in self.helper:
                    gpr,fpr=REAL[callee]
                    (self.direct if callee in DEPEND else self.inner).append([callee,self.r[31],self.r[29],self.r[28],
                        [self.rebase(x)for x in self.r[4:4+gpr]],self.f[12:12+fpr]])
            return nxt
        return block


def difference(a,b):
    return len(a),len(b),[(i,x,y)for i,(x,y) in enumerate(zip(a,b))if x!=y][:4]


def replay(row):
    """The original instructions must reproduce every modeled effect. Reads are compared as a set."""
    assert not row.negative
    m=Traced(row)
    m.run(TARGETS[row.name],budget=20000,resume=True)
    tag=(row.name,row.variant)
    outside=lambda seq:[w for w in seq if row.ordinary(w[0])]
    inside=lambda seq:sorted(w for w in seq if not row.ordinary(w[0]))
    assert m.order==row.order,(tag,'order',difference(m.order,row.order))
    assert m.calls==row.events,(tag,'events',difference(m.calls,row.events))
    assert m.direct==row.direct,(tag,'helpers',difference(m.direct,row.direct))
    assert m.inner==row.inner,(tag,'bodies',difference(m.inner,row.inner))
    assert outside(m.writes)==outside(row.writes),(tag,'writes',difference(outside(m.writes),outside(row.writes)))
    assert inside(m.writes)==inside(row.writes),(tag,'frame',difference(inside(m.writes),inside(row.writes)))
    assert {r for r in m.reads if row.ordinary(r[0])}=={r for r in row.reads if row.ordinary(r[0])},(tag,'reads',
        sorted((hx(p),n)for p,n in m.reads if row.ordinary(p)and(p,n)not in row.reads),
        sorted((hx(p),n)for p,n in row.reads if row.ordinary(p)and(p,n)not in m.reads))
    assert m.global_data==row.after,tag
    assert m.mem[DATA:]==row.expected[DATA:] and m.mem[:DATA]==row.original[:DATA],tag
    if row.result is not None:assert m.rebase(m.r[2])==row.result,(tag,hx(m.r[2]),hx(row.result))
    if row.f0 is not None:assert m.f[0]==row.f0,tag
    assert all(m.r[k]==row.reg[k] for k in REGISTERS),tag
    assert all(m.f[k]==row.freg[k] for k in PRESERVED),tag
    assert not m.hooks and not m.imports and not m.external and not m.frames
    return dict(reads=sha(canonical(sorted(m.reads))),writes=m.writes,helpers=m.direct,bodies=m.inner,
                order=m.order,services=len(m.calls),blocks=sorted(map(hx,m.visited)))
