"""Field updates and dispatch with observed service calls. Valid aligned receivers are live
throughout each case. Replies and deliberate observer edits exercise reloads. No service internals
or global side effects beyond the specified boundary are claimed.
"""
import functools, struct, sys
from pt_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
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
PREFIX='pt'
UNIT='state_calls'
ABOUT="""Field updates and dispatch with observed service calls. Valid aligned receivers are live
throughout each case. Replies and deliberate observer edits exercise reloads. No service internals
or global side effects beyond the specified boundary are claimed."""
CONTROLS='Observe handler arguments, live fields, order, immediate return values, signed limits, masks, and adjacent bytes. The -1 condition is a stress case.'
TAG=0x5e9a1001
SERVICE=dict(readCondition_08b0d940=['ptr','s32'],writeCondition_08b0d904=['ptr','s32','s32'],
    findEntry_08861bfc=['ptr','s32'],prepareFields_0887d228=['ptr','ptr','ptr'],
    guardActive_08aabb88=[],releaseGuard_08aabaf4=['u32'],checkChild_08a1a2ec=['ptr'],
    stateReady_08906de4=['ptr'],next_08b24720=['ptr'],prev_08b246f0=['ptr'],setState_0890f28c=['ptr','s32'],
    selectItem_08907f9c=['ptr','s32'],releaseItem=['ptr'],setPair_0890816c=['ptr','s32'])
REAL={}
DERIVED=()
CAPACITY=12
LENGTH,SP,DATA=0x2100,0x2000,0xb00
AREA,LIMIT=0x08c00000,0x08f00000
THUNK=0x08880000
WRAPPERS=THUNK+0x8000
GLOBAL_WORDS=[]
ARGS=dict(resetCondition_08832f40=['ptr'],addEntry_08861c90=['ptr','s32','u8','s32'],
          prepareOnce_0887d108=['ptr'],clearGuard_08887e54=['bytes'],checkChildren_0889e57c=['ptr'],
          checkState_088e4548=['ptr'],unlinkPair_08904a3c=['ptr','ptr'],resetState_0890562c=['ptr','ptr'],
          clearItems_0890849c=['ptr'])
RETURNS={n:('s32' if n.startswith('check') else 'void') for n in ARGS}
CONTRACT=dict(replies={'findEntry_08861bfc':'nullable','next_08b24720':'nullable','prev_08b246f0':'nullable',
    'readCondition_08b0d940':'s32','guardActive_08aabb88':'s32','stateReady_08906de4':'s32','checkChild_08a1a2ec':'s32'},
    edits={n:[0,1] for n in SERVICE})


FRAMES={
    'addEntry_08861c90':(16, ((16, 0), (17, 4), (18, 8), (31, 12))),
    'checkChildren_0889e57c':(16, ((16, 0), (17, 4), (31, 8))),
    'checkState_088e4548':(16, ((16, 0), (17, 4), (31, 8))),
    'clearGuard_08887e54':(16, ((16, 0), (31, 4))),
    'clearItems_0890849c':(16, ((16, 0), (17, 4), (31, 8))),
    'prepareOnce_0887d108':(16, ((31, 0),)),
    'resetCondition_08832f40':(16, ((16, 0), (17, 4), (31, 8))),
    'resetState_0890562c':(16, ((16, 0), (17, 4), (31, 8))),
    'unlinkPair_08904a3c':(16, ((16, 0), (17, 4), (31, 8))),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


DEPTHS={n:FRAMES[n][0] for n in ARGS}
def install(name,fn,setup,scenes):
    MODELS[name]=fn
    SCENES[name]=[lambda c,z=z:setup(c,c.data(64),*z) for z in scenes]
def observe(c,*addresses):
    assert len(addresses)==4
    c.watch=list(addresses)

def init_cond(c,p,x):
    c.status=x
    c.poke_bytes(p+955,bytes([x%256]))
    observe(c,p+944,p+952,p+1032,p+1036)
    return p,
def cond(c,p):
    state=c.call('readCondition_08b0d940',p+944,1,reply=c.status)
    if state in (0,1):c.call('writeCondition_08b0d904',p+944,1,2,edits=[(p+952,(c.peek(p+952)&0xffffff)|0x02000000)])
    c.store(p+1032,bits(-2.0))
install('resetCondition_08832f40',cond,init_cond,[(v,) for v in (0,1,2,255,-1)])

def setup_entry(c,p,index,flag,mode,count):
    for k in range(50):
        c.poke(p+k*8,0x550000+k,0x946adb00+(k!=index))
    c.entry=p+index*8 if index>=0 else 0
    c.poke(p+400,0x712ad500+count)
    hit=c.entry or p+8*49
    observe(c,hit,hit+4,p+400,p+404)
    return p,-5200-c.index,flag,mode
def add(c,p,handle,flag,mode):
    at=c.call('findEntry_08861bfc',p,mode,reply=c.entry)
    if at:
        c.store(at,handle)
        c.store(at+4,flag,1)
        c.store(p+400,c.load(p+400,1)+1,1)
install('addEntry_08861c90',add,setup_entry,[(0,1,0,49),(49,255,1,49),(17,0x80,-1,49),(-1,15,0,50),(20,0,54,255)])

def init_once(c,p,x):
    c.poke(p+384,x)
    observe(c,p+384,p+304,p+16,p+64)
    return p,
def once(c,p):
    flags=c.load(p+384)
    if not flags&2:
        c.store(p+384,flags|2)
        c.call('prepareFields_0887d228',p+304,p+16,p+64,edits=[(p+304,12345)])
install('prepareOnce_0887d108',once,init_once,[(x,)for x in (0,2,0xfffffffd,0xffffffff,0x8051,0x8053)])

def init_guard(c,p,byte,status):
    c.status=status
    c.poke(p,0xeffa1500+byte)
    observe(c,p-4,p,p+4,p+8)
    return p,
def guard(c,p):
    if c.load(p,1):
        if c.call('guardActive_08aabb88',reply=c.status):
            c.call('releaseGuard_08aabaf4',0,edits=[(p,0x45671299)])
        c.store(p,0,1)
install('clearGuard_08887e54',guard,init_guard,[(0,1),(255,0),(1,1),(128,1)])

def init_check(c,p,status):
    c.status=status
    c.poke(p+8,p+0x200)
    c.poke(p+0x200,0x31720b00+int(status==1))
    observe(c,p,p+8,p+0x200,p+0x204)
    return p,
def child(c,p):
    a=c.load(p+8)
    return int(bool(c.call('checkChild_08a1a2ec',a,reply=c.status,edits=[(a,0x31504606)])))
install('checkChildren_0889e57c',child,init_check,[(0,),(1,),(0x80,),(0xff,)])

def init_state(c,p,first,status,last):
    c.status=status
    c.poke(p+2120,first)
    c.poke(p+2228,last)
    c.poke(p+0x1c8,0)
    c.poke(p+0x4e4,bits(1.0))
    observe(c,p+2120,p+2228,p,p+4)
    return p,
def check_state(c,p):
    ok=c.load(p+2120)==0
    if not c.call('stateReady_08906de4',p,reply=c.status,edits=[(p+2120,1 if ok else 0)]):
        exception=c.load(p+2228)==0x37
        ok=ok and exception
    return int(ok)
install('checkState_088e4548',check_state,init_state,[(f,s,t) for f in (0,0x10000) for s in (0,1) for t in (0x37,0x137)]+[(f,1,40) for f in (0,0x10000)])

def init_links(c,p,left,right,shared):
    q=p+0x100
    c.a=q+0x40 if left else 0
    c.b=(q+0x40 if shared else q+0x60) if right else 0
    c.poke(q,(1 if left else 0xffff)<<16|((1 if shared else 2) if right else 0xffff))
    observe(c,q,q+0x40,q+0x60,q+4)
    return p,q
def unlink(c,ctx,q):
    a=c.call('next_08b24720',q,reply=c.a)
    b=c.call('prev_08b246f0',q,reply=c.b)
    if a:c.store(a,c.load(q,2),2)
    if b:c.store(b+2,c.load(q+2,2),2)
    c.store(q,65535,2)
    c.store(q+2,65535,2)
install('unlinkPair_08904a3c',unlink,init_links,[(0,0,0),(0,1,0),(1,0,0),(1,1,0),(1,1,1)])

def init_reset(c,p,f):
    c.status=f
    c.poke(p+36,bits(3.125))
    c.poke(p+1024+472,~f)
    observe(c,p+36,p+1024+472,p+1024,p+1024+476)
    return p,p+1024
def reset(c,p,q):
    c.call('setState_0890f28c',q,1,edits=[(q+472,c.status)])
    c.store(q+472,c.load(q+472)&0xfffff8ff|0x500)
    c.store(p+36,bits(-1000.0))
install('resetState_0890562c',reset,init_reset,[(x,)for x in (0,0xffffffff,0x901fa277,0x500,0x700)])

def init_items(c,p,x):
    c.status=x
    for i in range(13):c.poke(p+1396+28*i,x+i,i,0x103*i,10+i,11+i)
    observe(c,p+1396,p+1396+9*28,p+1396+10*28,p+0xca8)
    return p,
def items(c,p):
    c.call('selectItem_08907f9c',p,-1,edits=[(p+0xca8,0xffffffff)])
    for k in range(10):
        a=p+1396+28*k
        c.call('releaseItem',a,watch=[a,a+28,p+0xca8,p+1396],edits=[(a,0x1370000+k)])
    c.call('setPair_0890816c',p,0,edits=[(p+0xca8,0)])
install('clearItems_0890849c',items,init_items,[(0x500,),(0x43210000,)])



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
