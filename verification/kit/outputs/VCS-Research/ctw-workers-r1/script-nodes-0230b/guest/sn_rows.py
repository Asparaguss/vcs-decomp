"""Script table oracle: key lookup and insertion, iteration, node allocation and resizing.

The eight functions call each other as original code. Hashing, searching, growth, vector storage,
object links and error reports are modeled at their exact call sites. Error reports return, so the
steps after them are checked. Scripted edits move lists and nodes to expose stale pointers.
"""
import functools, struct, sys
from sn_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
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
PREFIX='sn'
UNIT='script_nodes'
ABOUT="""Script table oracle: key lookup and insertion, iteration, node allocation and resizing.

The eight functions call each other as original code. Hashing, searching, growth, vector storage,
object links and error reports are modeled at their exact call sites. Error reports return, so the
steps after them are checked. Scripted edits move lists and nodes to expose stale pointers."""
CONTROLS='Accepted interpreter state, emitter constant and table definitions of checkpoint 0230.'
TAG=0x5e5a3001
SERVICE=dict(findScriptIndex=['ptr','s32'],findScriptName=['ptr','ptr'],findScriptObject=['ptr','ptr'],growScriptTable=['ptr','ptr'],
    insertScriptIndex=['ptr','ptr','s32'],linkScriptObject=['ptr','ptr','u32'],reallocateVector=['ptr','nullable','u32','u32'],
    resizeScriptList=['ptr','ptr','s32'],scriptError=['ptr','opaque'],scriptIndexOf=['ptr'],scriptMainBucket=['ptr','ptr'])
REAL=dict(scriptKeyPosition=(3,0),lookupConstant=(2,0),insertConstant=(3,0),createScriptNode=(3,0),allocateScriptNodes=(3,0))
DERIVED=()
CAPACITY=24
LENGTH,SP,DATA=0x3000,0x2f00,0x1400
AREA,LIMIT=0x08c00000,0x08f00000
THUNK=0x08880000
WRAPPERS=THUNK+0x8000
GLOBAL_WORDS=[0x08babdd0,0x08babdd4]
ARGS=dict(scriptKeyPosition=['ptr','ptr','ptr'],nextScriptKey=['ptr','ptr','ptr'],allocateScriptNodes=['ptr','ptr','s32'],
    resizeScriptTable=['ptr','ptr','s32','s32'],newScriptTable=['ptr','s32','s32'],createScriptNode=['ptr','ptr','ptr'],
    lookupConstant=['ptr','ptr'],insertConstant=['ptr','ptr','ptr'])
RETURNS=dict(scriptKeyPosition='s32',nextScriptKey='u32',allocateScriptNodes='void',resizeScriptTable='void',newScriptTable='ptr',
    createScriptNode='ptr',lookupConstant='ptr',insertConstant='ptr')
CONTRACT=dict(replies=dict(findScriptIndex='ptr',findScriptName='ptr',findScriptObject='ptr',insertScriptIndex='ptr',reallocateVector='opaque',
    scriptIndexOf='s32',scriptMainBucket='ptr'),edits={})


FRAMES={
    'allocateScriptNodes':(32, ((31, 16),)),
    'createScriptNode':(32, ((16, 0), (17, 4), (18, 8), (19, 12), (31, 16))),
    'insertConstant':(16, ((17, 4), (18, 8), (16, 0), (31, 12))),
    'lookupConstant':(16, ((31, 0),)),
    'newScriptTable':(32, ((16, 0), (17, 4), (18, 8), (19, 12), (31, 16))),
    'nextScriptKey':(16, ((17, 4), (16, 0), (31, 8))),
    'resizeScriptTable':(64, ((19, 36), (20, 40), (30, 56), (16, 24), (17, 28), (18, 32), (21, 44), (22, 48), (23, 52), (31, 60))),
    'scriptKeyPosition':(16, ((17, 4), (18, 8), (16, 0), (31, 12))),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


STATE,MEMORY,TABLE,KEY,LIST,MOVED,NODES,FRESH,PLACE,NAME=0,0x60,0xc0,0xe0,0x100,0x200,0x300,0x480,0x600,0x700
LISTED,NODED,FREE,LENGTHAT=0xc,0x10,0x14,0x1c
def _deep(*names):return sum(FRAMES[k][0] for k in names)
DEPTHS=dict(scriptKeyPosition=_deep('scriptKeyPosition','lookupConstant'),nextScriptKey=_deep('nextScriptKey','scriptKeyPosition','lookupConstant'),
    allocateScriptNodes=_deep('allocateScriptNodes'),resizeScriptTable=_deep('resizeScriptTable','insertConstant','createScriptNode','lookupConstant'),
    newScriptTable=_deep('newScriptTable','allocateScriptNodes'),createScriptNode=_deep('createScriptNode','lookupConstant'),
    lookupConstant=_deep('lookupConstant'),insertConstant=_deep('insertConstant','createScriptNode','lookupConstant'))


def parts(table):return [table+LISTED,table+NODED,table+FREE,table+LENGTHAT]


def pick(c,name,other):
    """The next scripted answer of a service, or a default."""
    row=c.plan.get(name)
    return row.pop(0) if row else other


def truncated(x):
    """trunc.w.s with its saturated result outside the word range."""
    if x!=x or x>=2147483648.0:return 0x7fffffff
    return -0x80000000 if x<=-2147483648.0 else int(x)


# ---- effects, in original order
def lookup(c,table,key):
    kind=c.load(key,4,True)
    c.found+=1
    place=pick(c,'find',c.data(PLACE)+8*c.found)
    more=dict(reply=place,watch=parts(table),edits=pick(c,'find_edits',()))
    if kind==4:return c.call('findScriptName',table,c.load(key+4),**more)
    if kind==3:
        number=value(c.load(key+4))
        index=truncated(number)
        if single(float(index))==number:return c.call('findScriptIndex',table,index,**more)
    return c.call('findScriptObject',table,key,**more)


def insert(c,state,table,key):
    c.hold(s0=key,s1=table,s2=state)
    place=c.run('lookupConstant',table,key)
    c.store(table+6,0,1)
    if place&MASK!=c.sym('scriptNilValue'):return place
    kind=c.load(key)
    if kind==0:c.call('scriptError',state,c.sym('nilIndexMessage'),at=0,watch=parts(table))
    elif kind==3:
        number=value(c.load(key+4))
        if number!=number:c.call('scriptError',state,c.sym('numberIndexMessage'),at=1,watch=parts(table))
    return c.run('createScriptNode',state,table,key)


def create(c,state,table,key):
    node=c.call('scriptMainBucket',table,key,at=0,reply=pick(c,'bucket',None),watch=parts(table))&MASK
    if c.load(node+8):
        other=c.call('scriptMainBucket',table,node,at=1,reply=pick(c,'bucket',None),watch=[node,node+4,node+8,node+16])&MASK
        free=c.load(table+FREE)
        if other!=node:
            following=c.load(other+16)
            while following!=node:
                other=following
                following=c.load(other+16)
            c.store(other+16,free)
            whole=[c.load(node+4*k)for k in range(5)]
            for k,x in enumerate(whole):c.store(free+4*k,x)
            c.store(node+16,0)
            c.store(node+8,0)
        else:
            c.store(free+16,c.load(node+16))
            c.store(node+16,free)
            node=free
    kind,data=c.load(key),c.load(key+4)
    c.store(node,kind)
    c.store(node+4,data)
    free=c.load(table+FREE)
    while c.load(free):
        if free==c.load(table+NODED):break
        free-=20
        c.store(table+FREE,free)
    else:return node+8
    c.store(node+8,1)
    c.store(node+12,0)
    c.call('growScriptTable',state,table,watch=[node+8,node+12,table+NODED,table+FREE],edits=pick(c,'grow_edits',()))
    place=c.run('lookupConstant',table,key)&MASK
    c.store(place,0)
    return place


def allocate(c,state,table,exponent):
    F=c.frame
    count=I((1<<(exponent&31))&MASK)
    if exponent>24:
        for off,x in ((12,count),(4,table),(8,exponent),(0,state)):c.store(F+off,x)
        c.call('scriptError',state,c.sym('tableLimitMessage'),watch=parts(table))
    if exponent==0:
        nodes=c.load(state+0x10)+0x40
        c.store(table+NODED,nodes)
    else:
        for off,x in ((12,count),(8,exponent),(4,table)):c.store(F+off,x)
        nodes=c.call('reallocateVector',state,0,0,20*count,reply=c.data(FRESH),watch=parts(table))&MASK
        c.store(table+NODED,nodes)
        for k in range(max(count,0)):
            c.store(nodes+20*k+16,0)
            nodes=c.load(table+NODED)
            c.store(nodes+20*k,0)
            nodes=c.load(table+NODED)
            c.store(nodes+20*k+8,0)
            nodes=c.load(table+NODED)
    c.store(table+7,exponent,1)
    c.store(table+FREE,nodes+20*count-20)


def resize(c,state,table,length,exponent):
    F=c.frame
    before,power=c.load(table+LENGTHAT,4,True),c.load(table+7,1)
    old=c.load(table+NODED)
    count=1<<power
    if not power:
        for k,x in enumerate([c.load(old+4*k)for k in range(5)]):c.store(F+4*k,x)
        old=F
        c.store(c.load(state+0x10)+0x40,0)
        c.store(c.load(state+0x10)+0x48,0)
    if before<length:
        c.call('resizeScriptList',state,table,length,watch=parts(table),edits=[[table+LISTED,c.data(MOVED)],[table+LENGTHAT,length]])
    c.run('allocateScriptNodes',state,table,exponent)
    if length<before:
        c.store(table+LENGTHAT,length)
        entries=c.load(table+LISTED)
        for k in range(length,before):
            entry=entries+8*k
            if c.load(entry):
                c.store(F+20,count)
                place=c.call('insertScriptIndex',state,table,k+1,reply=c.data(PLACE)+0x80+8*(k%8),watch=[entry,entry+4,table+LISTED,table+LENGTHAT],
                             edits=pick(c,'list_edits',()))&MASK
                kind,data=c.load(entry),c.load(entry+4)
                c.store(place,kind)
                c.store(place+4,data)
                entries=c.load(table+LISTED)
        c.store(table+LISTED,c.call('reallocateVector',state,entries,8*before,8*length,at=0,reply=c.data(MOVED)+0x80 if length else 0,watch=parts(table)))
    for k in reversed(range(count)):
        node=old+20*k
        if c.load(node+8):
            c.hold(s0=state,s1=table,s2=k,s3=node)
            place=c.run('insertConstant',state,table,node)&MASK
            kind,data=c.load(node+8),c.load(node+12)
            c.store(place,kind)
            c.store(place+4,data)
    if power:c.call('reallocateVector',state,old,20*count,0,at=1,reply=0,watch=parts(table))


def fresh(c,state,length,exponent):
    table=c.call('reallocateVector',state,0,0,32,reply=c.data(TABLE))&MASK
    memory=c.load(state+0x10)
    # Linking an object may collect. The type table is read afterwards.
    c.call('linkScriptObject',state,table,5,watch=[state+0x10,memory+0x38,table,table+4],edits=[[memory+0x38,c.data(NAME)+0x40],[table+4,0x11220105]])
    c.store(table+6,0xff,1)
    c.store(table+8,c.load(memory+0x38))
    c.store(table+LISTED,0)
    c.store(table+LENGTHAT,0)
    c.store(table+7,0,1)
    c.store(table+NODED,0)
    c.call('resizeScriptList',state,table,length,watch=parts(table),edits=[[table+LISTED,c.data(LIST)],[table+LENGTHAT,length]])
    c.run('allocateScriptNodes',state,table,exponent)
    return table


def position(c,state,table,key):
    if not c.load(key):return -1
    index=c.call('scriptIndexOf',key,reply=pick(c,'index',-1),watch=[key,key+4,table+LENGTHAT,table+NODED])
    if index>=0 and c.load(table+LENGTHAT,4,True)>=index:return index-1
    place=c.run('lookupConstant',table,key)&MASK
    if place==c.sym('scriptNilValue'):c.call('scriptError',state,c.sym('invalidKeyMessage'),watch=parts(table))
    return ((place-c.load(table+NODED)-8)&MASK)//20+c.load(table+LENGTHAT)


def following(c,state,table,key):
    c.hold(s0=table,s1=key)
    k=I((c.run('scriptKeyPosition',state,table,key)+1)&MASK)
    length=c.load(table+LENGTHAT,4,True)
    if k<length:
        entries=c.load(table+LISTED)
        while k<length and not c.load(entries+8*k):k+=1
        if k<length:
            c.store(key,3)
            c.store(key+4,bits(float(k+1)))
            entries=c.load(table+LISTED)
            kind,data=c.load(entries+8*k),c.load(entries+8*k+4)
            c.store(key+8,kind)
            c.store(key+12,data)
            return 1
    k-=length
    count=1<<c.load(table+7,1)
    if k<count:
        nodes=c.load(table+NODED)
        while k<count and not c.load(nodes+20*k+8):k+=1
        if k<count:
            for source in (0,8):
                kind,data=c.load(nodes+20*k+source),c.load(nodes+20*k+source+4)
                c.store(key+source,kind)
                c.store(key+source+4,data)
            return 1
    return 0


MODELS.update(lookupConstant=lookup,insertConstant=insert,createScriptNode=create,allocateScriptNodes=allocate,resizeScriptTable=resize,
    newScriptTable=fresh,scriptKeyPosition=position,nextScriptKey=following)


# ---- cases
def number(x):return 3,bits(x)
NAN=(3,0x7fc00001)


def build(c,length=3,power=2,used=0,listed=0xff,key=(1,1),free=None,**plan):
    """A table with `length` array values and 1<<power nodes. Bits of `listed` and `used` mark the filled ones."""
    n=c.index
    c.plan,c.found=dict(plan),0
    state,memory,table=c.data(STATE),c.data(MEMORY),c.data(TABLE)
    c.poke(state+0x10,memory)
    c.poke(memory+0x34,5,c.data(NAME))
    c.poke(memory+0x40,*((4,c.data(NAME),3,bits(2.5+n),0) if not power and used else (0,0x1200+n,0,0x1300+n,0x1400+n)))
    nodes=c.data(NODES) if power else memory+0x40
    count=1<<power
    c.poke(table,0x08d00000,(power<<24)|0x5a0005,c.data(NAME),c.data(LIST),nodes,nodes+20*(count-1 if free is None else free),0x31000000+n,length)
    for k in range(16):
        c.poke(c.data(LIST)+8*k,3+k%3 if listed>>k&1 else 0,0x41000000+0x1111*k+n)
        c.poke(c.data(MOVED)+8*k,4-k%2 if listed>>(k+1)&1 else 0,0x42000000+0x2222*k+n)
    for k in range(8):
        full=used>>k&1
        if power:c.poke(nodes+20*k,3 if full else 0,bits(100.0+k),6 if full else 0,0x43000000+0x333*k+n,0)
        c.poke(c.data(PLACE)+8*k,0x700+k,0x44000000+k)
    c.poke(c.data(KEY),*key,0x2525,0x45000000+n)
    c.poke(c.data(NAME),0x08d00100,4,0x9e3779b9,3)
    return state,table,c.data(KEY)


def nil(c):return c.sym('scriptNilValue')
def node(k,area=None):return lambda c:c.data(NODES if area is None else area)+20*k
def settle(c,row):return [x(c) if callable(x) else x for x in row]


def scene(pattern,links=(),**change):
    """Arguments named by `pattern`. Plan entries may be functions of the case."""
    def make(c):
        late={k:change[k] for k in ('find','bucket','index') if k in change}
        state,table,key=build(c,**{k:v for k,v in change.items() if k not in late and not k.endswith('edits')})
        for k,v in late.items():c.plan[k]=settle(c,v)
        for k in ('find_edits','grow_edits','list_edits'):
            if k in change:c.plan[k]=[[[c.data(a),x(c) if callable(x) else x]for a,x in row]for row in change[k]]
        for a,b in links:c.poke(c.data(NODES)+20*a+16,c.data(NODES)+20*b)
        whole=dict(state=state,table=table,key=key)
        return tuple(whole.get(x,x) for x in pattern)
    return make


NAMED=(4,0)
def named(c):return c.data(NAME)


def keyed(pattern,key,**change):
    """A scene whose key may be a text object."""
    inner=scene(pattern,key=(0,0) if key is NAMED else key,**change)
    def make(c):
        args=inner(c)
        if key is NAMED:c.poke(c.data(KEY),4,c.data(NAME))
        return args
    return make


KEYS=(NAMED,number(1.0),number(1.5),number(0.0),(3,0x80000000),number(-7.0),number(2147483648.0),number(-2147483648.0),number(3e9),
    number(16777216.0),NAN,(3,0x7f800000),(3,0xff800000),(0,5),(1,1),(2,0x08d12345),(5,0x08d00200),(0xffffffff,0),(0x7fffffff,0))
FIND,INSERT,WALK=('table','key'),('state','table','key'),('state','table','key')
moves=[(TABLE+NODED,node(1)),(TABLE+LENGTHAT,9)]
SCENES.update(
    lookupConstant=[keyed(FIND,k)for k in KEYS]+[keyed(FIND,(5,0x08d00300),find=[nil])],
    insertConstant=[keyed(INSERT,NAMED),keyed(INSERT,number(4.0)),keyed(INSERT,NAMED,find=[nil],bucket=[node(1)]),
        keyed(INSERT,(0,7),find=[nil],bucket=[node(2)]),keyed(INSERT,NAN,find=[nil],bucket=[node(0)]),keyed(INSERT,number(-3.25),find=[nil],bucket=[node(3)]),
        keyed(INSERT,(1,1),find=[nil],bucket=[node(1),node(1)],used=2),keyed(INSERT,(5,0x08d00400),find=[nil],bucket=[node(0)],used=14)],
    createScriptNode=[scene(INSERT,bucket=[node(1)]),scene(INSERT,bucket=[node(3)]),scene(INSERT,bucket=[node(0)],used=8),scene(INSERT,bucket=[node(0)],used=14),
        scene(INSERT,((0,1),),bucket=[node(1),node(0)],used=3),scene(INSERT,((0,2),(2,1),(1,3)),bucket=[node(1),node(0)],used=7),
        scene(INSERT,((4,6),(6,2),(2,1),(1,0)),bucket=[node(1),node(4)],used=0x57,power=3),
        scene(INSERT,bucket=[node(2),node(2)],used=4),scene(INSERT,((2,1),),bucket=[node(2),node(2)],used=6,key=NAN),
        scene(INSERT,bucket=[node(0),node(0)],used=15,free=0),scene(INSERT,bucket=[node(1),node(1)],used=7,key=number(8.0),
            find=[node(4,FRESH)],grow_edits=[[(TABLE+NODED,node(0,FRESH)),(TABLE+FREE,node(7,FRESH))]]),
        scene(INSERT,((0,1),),bucket=[node(1),node(0)],used=3,power=1,free=1,key=number(0.5)),scene(INSERT,bucket=[node(0)],power=1,free=0)],
    allocateScriptNodes=[scene(('state','table',e))for e in (0,1,2,3,-1,31,32,33)],
    resizeScriptTable=[scene(('state','table',*t[:2]),length=t[2],power=t[3],used=t[4],**(t[5] if len(t)>5 else {}))for t in (
        (0,0,0,0,0),(4,1,2,0,0),(4,2,2,0,1),(2,0,4,1,3),(0,2,4,2,0xb),(3,2,3,0,1,dict(find=[nil],bucket=[node(2,FRESH)])),
        (1,3,5,2,5,dict(find=[nil,nil],bucket=[node(6,FRESH),node(1,FRESH)])),(5,1,0,3,0xff),(0,0,8,1,0,dict(listed=0x55)),
        (2,1,6,0,0,dict(list_edits=[[(TABLE+LISTED,lambda c:c.data(MOVED))]])),(3,0,3,1,2,dict(find=[nil],bucket=[lambda c:c.data(MEMORY)+0x40])),(6,31,2,0,0),(1,32,1,1,1))],
    newScriptTable=[scene(('state',*t))for t in ((0,0),(4,0),(0,2),(3,1),(5,3))],
    scriptKeyPosition=[scene(WALK,key=(0,3)),scene(WALK,index=[1]),scene(WALK,index=[3]),scene(WALK,index=[4],find=[lambda c:c.data(NODES)+20*2+8]),
        scene(WALK,index=[0]),scene(WALK,index=[-1],find=[lambda c:c.data(NODES)+8]),scene(WALK,index=[-0x80000000],find=[nil]),
        scene(WALK,index=[0x7fffffff],key=number(9.0),find=[lambda c:c.data(NODES)+20*3+8],find_edits=[moves]),scene(WALK,index=[1],length=0,find=[lambda c:c.data(NODES)+28])],
    nextScriptKey=[scene(WALK,key=(0,0)),scene(WALK,key=(0,0),listed=4),scene(WALK,key=(0,0),listed=0),scene(WALK,key=(0,0),length=0,used=1),
        scene(WALK,key=(0,0),length=0,used=8),scene(WALK,index=[1]),scene(WALK,index=[2],listed=3,used=4),scene(WALK,index=[3],used=2),
        scene(WALK,index=[3],used=0),scene(WALK,find=[lambda c:c.data(NODES)+8],used=0xc),scene(WALK,find=[lambda c:c.data(NODES)+68],used=15),
        scene(WALK,find=[lambda c:c.data(NODES)+28],used=3),scene(WALK,key=(0,0),length=0,power=0,used=1),scene(WALK,key=(0,0),length=0,power=0)])



SCENES['nextScriptKey'].append(scene(WALK,key=(0,0),length=2,listed=2))
SCENES['resizeScriptTable'].append(scene(('state','table',1,1),length=2,power=1,used=0,listed=1))
SCENES['allocateScriptNodes'].append(scene(('state','table',4)))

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
