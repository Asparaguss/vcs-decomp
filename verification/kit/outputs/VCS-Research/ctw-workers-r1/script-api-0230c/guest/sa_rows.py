"""Script interface oracle: stack slots, table access, protected calls, chunk loading and memory limits.

Every read, ordered write and call was taken from the original instructions. The slot lookup and its
special index routine run as original code. Table, call, parser, text and collector routines are
modeled at their exact call sites. The stack growth and collector models move the stack and the call
frame that points into it, so stale pointers fail.
"""
import functools, struct, sys
from sa_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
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
PREFIX='sa'
UNIT='script_api'
ABOUT="""Script interface oracle: stack slots, table access, protected calls, chunk loading and memory limits.

Every read, ordered write and call was taken from the original instructions. The slot lookup and its
special index routine run as original code. Table, call, parser, text and collector routines are
modeled at their exact call sites. The stack growth and collector models move the stack and the call
frame that points into it, so stale pointers fail."""
CONTROLS='Accepted interpreter state, emitter constant, input stream and table definitions of checkpoint 0230.'
TAG=0x5e5a0001
SERVICE=dict(growScriptStack=['ptr','s32'],stepScriptCollector=['ptr'],formatScriptText=['ptr','opaque','opaque'],
    readScriptValue=['ptr','ptr','ptr','s32'],lookupConstant=['ptr','ptr'],findScriptIndex=['ptr','s32'],
    insertConstant=['ptr','ptr','ptr'],insertScriptIndex=['ptr','ptr','s32'],executeScriptCall=['ptr','ptr','s32'],
    guardScriptCall=['ptr','opaque','opaque','s32','s32'],openScriptStream=['opaque','opaque','opaque','opaque'],
    peekScriptStream=['opaque'],parseScriptGuarded=['ptr','opaque','u32'],writeScriptProto=['ptr','ptr','opaque','opaque'],
    concatScriptValues=['ptr','s32','s32'],internScriptKey=['ptr','opaque','u32'])
REAL=dict(scriptSlot=(2,0),specialScriptValue=(2,0))
# Entries of the type name table, reached by index from its relocated address.
DERIVED=tuple(0x08b88360+4*k for k in range(1,9))
CAPACITY=4
LENGTH,SP,DATA=0x1000,0xf00,0x600
AREA,LIMIT=0x08c00000,0x08f00000
THUNK=0x08880000
WRAPPERS=THUNK+0x8000
# Type name pointers, and the words that hold the short text constants.
GLOBAL_WORDS=[0x08b88360+4*k for k in range(9)]+[0x08ba9e10,0x08ba9e1c,0x08ba9e20,0x08ba9e2c]
ARGS=dict(scriptSlot=['ptr','s32'],pushScriptValue=['ptr','ptr'],reserveScriptStack=['ptr','s32'],replaceScriptValue=['ptr','s32'],
    copyScriptValue=['ptr','s32'],scriptTypeName=['ptr','s32'],pushScriptFormatList=['ptr','opaque','opaque'],readScriptPair=['ptr','s32'],
    readScriptRaw=['ptr','s32'],readScriptIndex=['ptr','s32','s32'],pushScriptEnvironment=['ptr','s32'],assignScriptRaw=['ptr','s32'],
    assignScriptIndex=['ptr','s32','s32'],runScriptCall=['ptr','ptr'],callScriptProtected=['ptr','s32','s32','s32'],
    loadScript=['ptr','opaque','opaque','opaque'],dumpScript=['ptr','opaque','opaque'],setScriptThreshold=['ptr','u32'],
    joinScriptValues=['ptr','s32'],scriptCapture=['ptr','s32','s32','ptr'])
RETURNS=dict(scriptSlot='nullable',pushScriptValue='void',reserveScriptStack='u32',replaceScriptValue='void',copyScriptValue='void',
    scriptTypeName='opaque',pushScriptFormatList='opaque',readScriptPair='void',readScriptRaw='void',readScriptIndex='void',
    pushScriptEnvironment='void',assignScriptRaw='void',assignScriptIndex='void',runScriptCall='void',callScriptProtected='s32',
    loadScript='s32',dumpScript='u32',setScriptThreshold='void',joinScriptValues='void',scriptCapture='nullable')
CONTRACT=dict(replies=dict(readScriptValue='ptr',lookupConstant='ptr',findScriptIndex='ptr',insertConstant='ptr',insertScriptIndex='ptr'),edits={})


FRAMES={
    'assignScriptIndex':(16, ((17, 4), (16, 0), (18, 8), (31, 12))),
    'assignScriptRaw':(16, ((16, 0), (17, 4), (31, 8))),
    'callScriptProtected':(32, ((17, 12), (16, 8), (18, 16), (31, 20))),
    'copyScriptValue':(16, ((16, 0), (31, 4))),
    'dumpScript':(16, ((31, 0),)),
    'joinScriptValues':(16, ((17, 4), (16, 0), (31, 8))),
    'loadScript':(32, ((16, 20), (31, 24))),
    'pushScriptEnvironment':(16, ((16, 0), (31, 4))),
    'pushScriptFormatList':(16, ((18, 8), (17, 4), (16, 0), (31, 12))),
    'pushScriptValue':(16, ((16, 0), (31, 4))),
    'readScriptIndex':(16, ((17, 4), (16, 0), (31, 8))),
    'readScriptPair':(16, ((16, 0), (31, 4))),
    'readScriptRaw':(16, ((16, 0), (31, 4))),
    'replaceScriptValue':(16, ((16, 0), (17, 4), (31, 8))),
    'reserveScriptStack':(16, ((16, 0), (17, 4), (31, 8))),
    'runScriptCall':(16, ((31, 0),)),
    'scriptCapture':(16, ((16, 0), (17, 4), (31, 8))),
    'scriptSlot':(16, ((31, 0),)),
    'scriptTypeName':(0, ()),
    'setScriptThreshold':(16, ((31, 0),)),
    'specialScriptValue':(0, ()),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


# Offsets inside the data area of one case.
STATE,MEMORY,CALL,STACK,MOVED,TABLE,NATIVE,CLOSURE,PROTO,NAMES,TEXTS,CELLS,OUT,PLACE,REQUEST=(
    0,0x60,0x100,0x140,0x1c0,0x240,0x260,0x2a0,0x2d0,0x320,0x330,0x380,0x3b0,0x3c0,0x400)
SLOTS=16
REGISTRY,GLOBALTABLE=-10000,-10001
NESTED={'replaceScriptValue','copyScriptValue','readScriptPair','readScriptRaw','readScriptIndex','pushScriptEnvironment','assignScriptRaw',
    'assignScriptIndex','callScriptProtected','scriptCapture'}
DEPTHS={k:max(FRAMES[k][0]+(FRAMES['scriptSlot'][0] if k in NESTED else 0),0x10) for k in RETURNS}


# ---- input states
def build(c,used=4,below=2,room=8,due=False):
    """A state whose current call starts after `below` values and holds `used` values.
    `due` is whether the memory limit is reached, or the exact pair of limit and used amount."""
    d=c.data
    st=d(STATE)
    base=d(STACK)+8*below
    top=base+8*used
    c.poke(st+8,top,base,d(MEMORY),d(CALL),top+8*room,d(STACK))
    c.poke(st+0x40,5,d(TABLE))
    c.poke(d(MEMORY)+0x20,*(due if type(due) is tuple else (0x9000,0x9000+c.variant if due else 0x8fff-c.variant)))
    c.poke(d(MEMORY)+0x2c,5,d(TABLE)+4)
    c.poke(d(CALL),base,top+8)
    # Kinds of plain values are only copied. They all differ, so a missing copy changes memory.
    for k in range(SLOTS):c.poke(d(STACK)+8*k,0x30+k,0x40a00000+0x1101*k)
    # The slot below the base holds the running native function with two captured values.
    c.poke(d(NATIVE)+4,0x02010006,0,0x08990000,5,d(TABLE)+8,3,0x3fc00000)
    c.poke(base-8,6,d(NATIVE))
    c.poke(d(CLOSURE)+4,0x03000006,0,d(PROTO),5,d(TABLE)+12,d(CELLS),d(CELLS)+12,d(CELLS)+24)
    c.poke(d(PROTO)+0x1c,d(NAMES),0,2)
    c.poke(d(NAMES),*(d(TEXTS)+24*k for k in range(3)))
    for k in range(3):c.poke(d(CELLS)+12*k+8,d(STACK)+8*k)
    for k in range(4):c.poke(d(PLACE)+8*k,3+k,0x51200000+0x707*k)
    return st


def slot(c,index,kind,bits):
    """Set the value that a positive or negative index names."""
    base,top=(word(c.raw,STATE+DATA+o)for o in (0xc,8))
    c.poke(base+8*index-8 if index>0 else top+8*index,kind,bits)


INDICES=(1,3,-1,-3,REGISTRY,GLOBALTABLE,-10002,-10003)


def indexed(*more,due=False,table=False):
    """One scene for each index form: from the base, from the top, registry, globals and captured values."""
    def make(index,k):
        def scene(c):
            st=build(c,used=4+k%3,below=1+k%4)
            if table and index>-100:slot(c,index,5,c.data(TABLE))
            return (st,index,*(m[k%len(m)]for m in more))
        return scene
    return [make(i,k)for k,i in enumerate(INDICES)]


def moved(c):
    """Edits of a moving stack: the state and the current call frame point into the new one."""
    st,call=c.data(STATE),c.data(CALL)
    delta=MOVED-STACK
    return [[p,c.peek(p)+delta]for p in (st+8,st+0xc,st+0x18,st+0x1c,call,call+4)]


def topline(c):return [c.data(STATE)+o for o in (8,0xc,0x14,0x18)]


def copy(c,to,source):
    c.store(to,c.load(source))
    c.store(to+4,c.load(source+4))


# ---- effects, in original order
def special(c,st,index):
    if index>=-9999:return c.load(st+8)+8*index
    if index==REGISTRY:return c.load(st+0x10)+0x2c
    if index==GLOBALTABLE:return st+0x40
    function=c.load(st+0xc)-8
    closure=c.load(function+4)
    number=GLOBALTABLE-index
    if c.load(closure+7,1)<number:return 0
    return c.load(function+4)+8*number+8


def slotOf(c,st,index):
    if index>0:return c.load(st+0xc)+8*index-8
    return c.run('specialScriptValue',st,index)


def due(c,st):
    memory=c.load(st+0x10)
    if c.load(memory+0x24)>=c.load(memory+0x20):c.call('stepScriptCollector',st,edits=moved(c),watch=topline(c))


def pushValue(c,st,value):
    top=c.load(st+8)
    copy(c,top,value)
    if c.load(st+0x18)-c.load(st+8)<=8:c.call('growScriptStack',st,1,edits=moved(c),watch=topline(c))
    c.store(st+8,c.load(st+8)+8)


def reserve(c,st,count):
    top=c.load(st+8)
    if (top-c.load(st+0xc))//8+count>2048:return 0
    if c.load(st+0x18)-top<=8*count:c.call('growScriptStack',st,count,edits=moved(c),watch=topline(c))
    limit=c.load(st+8)+8*count
    call=c.load(st+0x14)
    if c.load(call+4)<limit:c.store(call+4,limit)
    return 1


def replace(c,st,index):
    source=c.load(st+8)-8
    copy(c,c.run('scriptSlot',st,index),source)
    c.store(st+8,c.load(st+8)-8)


def duplicate(c,st,index):
    source=c.run('scriptSlot',st,index)
    copy(c,c.load(st+8),source)
    c.store(st+8,c.load(st+8)+8)


def typeName(c,st,kind):
    return c.sym('noScriptType') if kind==-1 else c.load(c.sym('scriptTypeNames')+4*kind)


def formatList(c,st,form,values):
    due(c,st)
    return c.call('formatScriptText',st,form,values,watch=topline(c))


def readPair(c,st,index):
    table=c.run('scriptSlot',st,index)
    found=c.call('readScriptValue',st,table,c.load(st+8)-8,0,reply=c.data(PLACE),watch=topline(c),edits=[[st+8,c.peek(st+8)+8]])
    copy(c,c.load(st+8)-8,found)


def readRaw(c,st,index):
    table=c.run('scriptSlot',st,index)
    key=c.load(st+8)-8
    found=c.call('lookupConstant',c.load(table+4),key,reply=c.data(PLACE)+8,watch=[key,key+4,st+8,st+0xc],edits=[[st+8,c.peek(st+8)+8]])
    copy(c,c.load(st+8)-8,found)


def readIndex(c,st,index,number):
    table=c.run('scriptSlot',st,index)
    found=c.call('findScriptIndex',c.load(table+4),number,reply=c.data(PLACE)+16,watch=topline(c),edits=[[st+8,c.peek(st+8)+8]])
    copy(c,c.load(st+8),found)
    c.store(st+8,c.load(st+8)+8)


def environment(c,st,index):
    value=c.run('scriptSlot',st,index)
    source=st+0x40
    if c.load(value)==6:
        closure=c.load(value+4)
        if not c.load(closure+6,1):source=closure+0x10
    copy(c,c.load(st+8),source)
    c.store(st+8,c.load(st+8)+8)


def writeRaw(c,st,index):
    table=c.run('scriptSlot',st,index)
    top=c.load(st+8)
    place=c.call('insertConstant',st,c.load(table+4),top-16,reply=c.data(PLACE)+8,watch=[top-16,top-12,top-8,top-4],edits=[[st+8,top+24]])
    copy(c,place,top-8)
    c.store(st+8,c.load(st+8)-16)


def writeIndex(c,st,index,number):
    table=c.run('scriptSlot',st,index)
    top=c.load(st+8)
    place=c.call('insertScriptIndex',st,c.load(table+4),number,reply=c.data(PLACE)+24,watch=[top-8,top-4,st+8,st+0xc],edits=[[st+8,top+24]])
    copy(c,place,top-8)
    c.store(st+8,c.load(st+8)-8)


def runCall(c,st,request):
    c.call('executeScriptCall',st,c.load(request),c.load(request+4),watch=topline(c))


def protected(c,st,count,results,handler):
    offset=0
    if handler:offset=c.run('scriptSlot',st,handler)-c.load(st+0x1c)
    function=c.load(st+8)-8*count-8
    request=c.local(0)
    c.store(request,function)
    c.store(request+4,results)
    return c.call('guardScriptCall',st,c.sym('runScriptCall'),request,function-c.load(st+0x1c),offset,
                  reply=(0,1,2,4,-3)[c.variant%5],watch=[request,request+4,st+8,st+0x1c])


def loadChunk(c,st,read,data,label):
    stream=c.local(0)
    c.call('openScriptStream',stream,read,data,label or c.sym('unnamedChunk'))
    first=c.call('peekScriptStream',stream,reply=(0x1b,-1,0x23,0x9b,-0x65,0x1a)[c.variant%6])
    same=int(first==c.load(c.sym('binaryMark'),1,True))
    return c.call('parseScriptGuarded',st,stream,same,reply=(0,3,4,0,1)[c.variant%5],watch=topline(c))


def dump(c,st,write,data):
    value=c.load(st+8)-8
    if c.load(value)!=6:return 0
    closure=c.load(value+4)
    if c.load(closure+6,1) or c.load(closure+7,1):return 0
    c.call('writeScriptProto',st,c.load(closure+0xc),write,data,watch=topline(c))
    return 1


def threshold(c,st,amount):
    amount&=MASK
    memory=c.load(st+0x10)
    c.store(memory+0x20,MASK if amount>0x3fffff else amount<<10)
    memory=c.load(st+0x10)
    limit=c.load(memory+0x20)
    if not c.load(memory+0x24)<limit:c.call('stepScriptCollector',st,edits=moved(c),watch=[memory+0x20,memory+0x24,st+8,st+0xc])


def join(c,st,count):
    due(c,st)
    if count>=2:
        c.call('concatScriptValues',st,count,(c.load(st+8)-c.load(st+0xc))//8-1,watch=topline(c),edits=[[st+8,c.peek(st+8)+16]])
        c.store(st+8,c.load(st+8)-8*(count-1))
    elif count==0:
        top=c.load(st+8)
        c.store(top,4)
        c.store(top+4,c.call('internScriptKey',st,0,0,reply=c.data(TEXTS),watch=[top,st+8,st+0xc,st+0x10],edits=[[st+8,top+8]]))
        c.store(st+8,c.load(st+8)+8)


def capture(c,st,index,number,out):
    value=c.run('scriptSlot',st,index)
    if c.load(value)!=6:return 0
    closure=c.load(value+4)
    if c.load(closure+6,1):
        if c.load(closure+7,1)<number:return 0
        c.store(out,closure+8*number+8)
        return c.sym('emptyScriptText')
    proto=c.load(closure+0xc)
    if c.load(proto+0x24,signed=True)<number:return 0
    c.store(out,c.load(c.load(closure+4*number+0x14)+8))
    return c.load(c.load(proto+0x1c)+4*number-4)+16


MODELS.update(specialScriptValue=special,scriptSlot=slotOf,pushScriptValue=pushValue,reserveScriptStack=reserve,replaceScriptValue=replace,
    copyScriptValue=duplicate,scriptTypeName=typeName,pushScriptFormatList=formatList,readScriptPair=readPair,readScriptRaw=readRaw,
    readScriptIndex=readIndex,pushScriptEnvironment=environment,assignScriptRaw=writeRaw,assignScriptIndex=writeIndex,runScriptCall=runCall,
    callScriptProtected=protected,loadScript=loadChunk,dumpScript=dump,setScriptThreshold=threshold,joinScriptValues=join,scriptCapture=capture)


# ---- cases
def captures(index,count):
    """The running native function has `count` captured values."""
    def scene(c):
        st=build(c)
        c.poke(c.data(NATIVE)+4,count<<24|0x00010006)
        return st,index
    return scene


def functionSlot(index,which,*more,count=None):
    def scene(c):
        st=build(c,used=5)
        if count is not None:c.poke(c.data(NATIVE)+4,count<<24|0x00010006)
        if which is not None:slot(c,index,6,c.data(which))
        return (st,index,*(m(c) if callable(m) else m for m in more))
    return scene


def rooms(root):
    return [lambda c,r=r:(build(c,room=r),c.data(PLACE)+8*(r%4)) for r in (0,1,2,5)]


def reserving(count,room,limit,used=4):
    def scene(c):
        st=build(c,used=used,room=room)
        if limit is not None:c.poke(c.data(CALL)+4,word(c.raw,DATA+STATE+8)+8*limit)
        return st,count
    return scene


def chunk(k):
    def scene(c):
        c.set('binaryMark',(0x1b,0x1b,0x1b,0x1b,0x9b,0x1b)[k],1)
        return build(c),0x08991000+16*k,0x08d10000+k,0 if k in (0,3) else 0x08a21000+k
    return scene


def dumping(kind,flags,which=CLOSURE):
    def scene(c):
        st=build(c)
        c.poke(c.data(which)+4,flags)
        slot(c,-1,kind,c.data(which))
        return st,0x08992000,0x08d20000+c.variant
    return scene


def limited(amount,used):
    def scene(c):
        st=build(c)
        c.poke(c.data(MEMORY)+0x24,used)
        return st,amount
    return scene


def requested(k):
    def scene(c):
        st=build(c)
        c.poke(c.data(REQUEST),c.data(STACK)+8*k,(0,1,-1)[k])
        return st,c.data(REQUEST)
    return scene


def named(k):
    def scene(c):
        for j in range(9):c.initial[c.sym('scriptTypeNames')+4*j]=0x08b88400+16*j
        return build(c),k
    return scene


VALID=slice(0,7)
# Pairs of memory limit and used amount at the unsigned edges.
EVEN,FULL,PAST=(0x9000,0x9000),(0xffffffff,5),(5,0xffffffff)
SCENES.update(
    scriptSlot=[*indexed(),captures(-10004,2),captures(-10004,200),captures(-10002,0),captures(-10257,255)],
    pushScriptValue=rooms('pushScriptValue'),
    reserveScriptStack=[reserving(*t)for t in ((3,8,1),(3,8,9),(3,3,1),(3,3,9),(3,2,3),(3,2,4),(4,1,0),(0,8,0),(2044,2045,1),(2045,8,1))],
    replaceScriptValue=indexed()[VALID],
    copyScriptValue=indexed()[VALID],
    scriptTypeName=[named(k)for k in (-1,0,1,4,8)],
    pushScriptFormatList=[lambda c,d=d:(build(c,due=d),0x08a22000+c.variant,0x08d30000)for d in (False,True,EVEN,FULL,PAST)],
    readScriptPair=indexed(table=True)[VALID],
    readScriptRaw=indexed(table=True)[VALID],
    readScriptIndex=indexed((1,-7,0x7fff),table=True)[VALID],
    pushScriptEnvironment=[*indexed()[VALID],functionSlot(2,NATIVE),functionSlot(2,CLOSURE),functionSlot(-2,CLOSURE)],
    assignScriptRaw=indexed(table=True)[VALID],
    assignScriptIndex=indexed((2,-1,77),table=True)[VALID],
    runScriptCall=[requested(k)for k in range(3)],
    callScriptProtected=[lambda c,t=t:(build(c),*t)for t in ((0,0,0),(1,-1,0),(2,1,1),(3,2,-2),(1,0,REGISTRY))],
    loadScript=[chunk(k)for k in range(6)],
    dumpScript=[dumping(6,0x00000006),dumping(6,0x01000006),dumping(6,0x00010006),dumping(5,0x00000006),dumping(6,0x02010006)],
    setScriptThreshold=[limited(*t)for t in ((0,0),(1,1023),(1,1024),(0x3fffff,0xfffffbff),(0x3fffff,0xfffffc00),(0x400000,5),(0xffffffff,0xffffffff),(40,0x5000),(0x200000,5),(0x400000,0xfffffffe),(5,0xffffffff))],
    joinScriptValues=[lambda c,t=t:(build(c,due=t[1]),t[0])for t in ((0,False),(1,False),(2,False),(4,True),(0,True),(1,True),(2,EVEN),(0,EVEN),(2,FULL),(0,FULL),(3,PAST))],
    scriptCapture=[functionSlot(1,None,1,lambda c:c.data(OUT)),functionSlot(1,NATIVE,1,lambda c:c.data(OUT)),functionSlot(-2,NATIVE,2,lambda c:c.data(OUT)),
        functionSlot(2,NATIVE,3,lambda c:c.data(OUT)),functionSlot(2,CLOSURE,1,lambda c:c.data(OUT)),functionSlot(-1,CLOSURE,2,lambda c:c.data(OUT)),
        functionSlot(2,CLOSURE,3,lambda c:c.data(OUT)),functionSlot(1,NATIVE,3,lambda c:c.data(OUT),count=200),functionSlot(1,NATIVE,1,lambda c:c.data(OUT),count=0)])



SCENES['reserveScriptStack'].append(reserving(2044,8,1,used=5))
SCENES['joinScriptValues'].append(lambda c:(build(c,used=5,due=False),2))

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
