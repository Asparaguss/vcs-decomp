"""Interpreter helper oracle: argument errors, metatables, library lists, counted tables and text buffers.

The 25 functions call each other as original code. The number push, whose float ends up in checked
memory, and the byte copy with its unaligned, word and vector paths also run as original code. All other interpreter routines are modeled at their exact call sites.
Scripted edits change buffer and call record words to expose stale values.
"""
import functools, struct, sys
from sx_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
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
PREFIX='sx'
UNIT='script_auxiliary'
ABOUT="""Interpreter helper oracle: argument errors, metatables, library lists, counted tables and text buffers.

The 25 functions call each other as original code. The number push, whose float ends up in checked
memory, and the byte copy with its unaligned, word and vector paths also run as original code. All other interpreter routines are modeled at their exact call sites.
Scripted edits change buffer and call record words to expose stale values."""
CONTROLS='Accepted interpreter state and callback table definitions of checkpoint 0230.'
TAG=0x5e5a5001
SERVICE=dict(findCallInfo=['ptr','s32','ptr'],describeCall=['ptr','opaque','ptr'],compareLabelKey=['opaque','opaque'],
    scriptFormatError=['ptr','opaque','opaque','opaque','opaque'],scriptTypeAt=['ptr','s32'],scriptTypeName=['ptr','s32'],
    pushScriptFormat=['ptr','opaque','opaque','opaque'],pushScriptKey=['ptr','opaque','u32'],pushScriptName=['ptr','opaque'],
    readScriptRaw=['ptr','s32'],scriptSetTop=['ptr','s32'],pushScriptTable=['ptr'],copyScriptValue=['ptr','s32'],assignScriptRaw=['ptr','s32'],
    pushScriptMetatable=['ptr','s32'],scriptToText=['ptr','s32'],scriptUserData=['ptr','s32'],removeScriptValue=['ptr','s32'],
    scriptArgumentCount=['ptr'],callScript=['ptr','s32','s32'],readScriptPair=['ptr','s32'],assignScriptPair=['ptr','s32'],
    insertScriptValue=['ptr','s32'],pushScriptCallback=['ptr','opaque','s32'],readScriptIndex=['ptr','s32','s32'],setScriptMetatable=['ptr','s32'],
    assignScriptIndex=['ptr','s32','s32'],popScriptInteger=['ptr','s32'],scriptTextLength=['ptr','s32'],joinScriptValues=['ptr','s32'],
    errorNumber=[],errorText=['s32'],loadScript=['ptr','opaque','ptr','opaque'],writeFormat=['ptr','opaque','opaque'],
    loadScriptFile=['ptr','opaque'],runLoadedScript=['ptr','s32'],stringBytes=['opaque'])
REAL=dict(scriptArgumentError=(3,0),scriptExpectedError=(3,0),pushMetatableField=(3,0),pushCountTable=(1,0),emptyTextBuffer=(1,0),
    balanceTextPieces=(1,0),prepareTextBuffer=(1,0),loadScriptText=(4,0),runScriptChunk=(4,0),pushScriptNumber=(1,1),copyImage=(3,0))
DERIVED=()
CAPACITY=32
LENGTH,SP,DATA=0x2c00,0x2b00,0x1a00
AREA,LIMIT=0x08c00000,0x08f00000
THUNK=0x08880000
WRAPPERS=THUNK+0xc000
GLOBAL_WORDS=[0x08ba3cac]
ARGS=dict(scriptArgumentError=['ptr','s32','opaque'],scriptExpectedError=['ptr','s32','opaque'],scriptTypeError=['ptr','s32','s32'],
    pushScriptPosition=['ptr','s32'],createNamedMetatable=['ptr','opaque'],pushNamedMetatable=['ptr','opaque'],checkNamedData=['ptr','s32','opaque'],
    pushMetatableField=['ptr','s32','opaque'],callMetatableField=['ptr','s32','opaque'],registerScriptLibrary=['ptr','opaque','ptr','s32'],
    pushCountTable=['ptr'],setElementCount=['ptr','s32','s32'],elementCount=['ptr','s32'],emptyTextBuffer=['ptr'],balanceTextPieces=['ptr'],
    prepareTextBuffer=['ptr'],appendBufferText=['ptr','opaque','u32'],finishTextBuffer=['ptr'],appendTopText=['ptr'],reportReadFailure=['ptr','s32'],
    loadScriptText=['ptr','opaque','u32','opaque'],reportScriptFailure=['ptr','s32'],runScriptFile=['ptr','opaque'],
    runScriptChunk=['ptr','opaque','u32','opaque'],runScriptText=['ptr','opaque'])
VOID='scriptTypeError pushScriptPosition pushNamedMetatable registerScriptLibrary pushCountTable setElementCount balanceTextPieces appendBufferText finishTextBuffer appendTopText reportScriptFailure'.split()
RETURNS={**{k:'s32' for k in ARGS},**{k:'void' for k in VOID},'checkNamedData':'opaque','prepareTextBuffer':'ptr'}
CONTRACT=dict(replies=dict(errorNumber='ptr'),edits={})


FRAMES={
    'appendBufferText':(32, ((20, 16), (16, 0), (18, 8), (17, 4), (19, 12), (31, 20))),
    'appendTopText':(32, ((16, 0), (19, 12), (17, 4), (18, 8), (31, 16))),
    'balanceTextPieces':(32, ((16, 0), (17, 4), (18, 8), (19, 12), (20, 16), (31, 20))),
    'callMetatableField':(16, ((17, 4), (18, 8), (16, 0), (31, 12))),
    'checkNamedData':(16, ((16, 0), (17, 4), (18, 8), (31, 12))),
    'createNamedMetatable':(16, ((16, 0), (17, 4), (31, 8))),
    'elementCount':(16, ((17, 4), (16, 0), (18, 8), (31, 12))),
    'emptyTextBuffer':(16, ((16, 0), (17, 4), (31, 8))),
    'finishTextBuffer':(16, ((16, 0), (31, 4))),
    'loadScriptText':(16, ((31, 8),)),
    'prepareTextBuffer':(16, ((16, 0), (31, 4))),
    'pushCountTable':(16, ((16, 0), (31, 4))),
    'pushMetatableField':(16, ((17, 4), (16, 0), (31, 8))),
    'pushNamedMetatable':(16, ((16, 0), (31, 4))),
    'pushScriptPosition':(112, ((16, 96), (31, 100))),
    'registerScriptLibrary':(32, ((17, 4), (18, 8), (19, 12), (16, 0), (20, 16), (21, 20), (31, 24))),
    'reportReadFailure':(32, ((16, 0), (17, 4), (18, 8), (19, 12), (31, 16))),
    'reportScriptFailure':(16, ((16, 0), (17, 4), (18, 8), (31, 12))),
    'runScriptChunk':(16, ((16, 0), (31, 4))),
    'runScriptFile':(16, ((16, 0), (31, 4))),
    'runScriptText':(16, ((16, 0), (17, 4), (31, 8))),
    'scriptArgumentError':(112, ((17, 100), (16, 96), (18, 104), (31, 108))),
    'scriptExpectedError':(32, ((17, 4), (16, 0), (18, 8), (19, 12), (31, 16))),
    'scriptTypeError':(16, ((16, 0), (17, 4), (31, 8))),
    'setElementCount':(32, ((120, 0), (17, 8), (18, 12), (16, 4), (31, 16))),
    'copyImage':(0, ()),
    'pushScriptNumber':(0, ()),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


STATE,BUFFER,LIST,ERROR,FILES,LOG,SOURCE=0,0x60,0x480,0x4c0,0x4d0,0x4e0,0x500
REGISTRY,GLOBALTABLE=-10000,-10001
NEXT,PIECES,OWNER,BYTES=0,4,8,12
# The short error format passes four arguments. The fifth register is not part of that call: no code here
# writes it, so it keeps the value from entry. That value equals the mark the replay leaves in it.
UNSET=0xdead0008
NESTED=dict(scriptExpectedError=['scriptArgumentError'],scriptTypeError=['scriptExpectedError'],callMetatableField=['pushMetatableField'],
    setElementCount=['pushCountTable'],elementCount=['pushCountTable'],prepareTextBuffer=['emptyTextBuffer','balanceTextPieces'],
    appendBufferText=['prepareTextBuffer'],finishTextBuffer=['emptyTextBuffer'],appendTopText=['emptyTextBuffer','balanceTextPieces'],
    runScriptChunk=['loadScriptText'],runScriptText=['runScriptChunk'])
def _deep(k):return FRAMES[k][0]+max([0,*(_deep(x) for x in NESTED.get(k,()))])
DEPTHS={k:_deep(k) for k in RETURNS}


def pick(c,name,other):
    row=c.plan.get(name)
    return row.pop(0) if row else other


def ask(c,name,*args,at=None,default=None,**more):
    """A service whose answer the scene may script."""
    return c.call(name,*args,at=at,reply=pick(c,name,default),**more)


def signed(c,p):return c.load(p,4,True)


# ---- argument errors and positions
def argumentError(c,state,argument,message):
    F=c.frame
    record=[F+4,F+8,F+0x14,F+0x20]
    c.call('findCallInfo',state,0,F)
    c.call('describeCall',state,c.sym('infoName'),F,watch=record,edits=[[F+4,c.plan['name']],[F+8,0x08b10000+c.index]])
    same=ask(c,'compareLabelKey',c.load(F+8),c.sym('methodKind'),default=1,watch=record,edits=pick(c,'rename',lambda F:())(F))==0
    name=c.load(F+4)
    if same:
        argument=I((argument-1)&MASK)
        if argument==0:return c.call('scriptFormatError',state,c.sym('selfMessage'),name,message,UNSET,at=0,watch=record)
    if not name:
        name=c.sym('unknownName')
        c.store(F+4,name)
    return c.call('scriptFormatError',state,c.sym('argumentMessage'),argument,name,message,at=1,watch=record)


def expectedError(c,state,argument,expected):
    kind=ask(c,'scriptTypeAt',state,argument)
    given=c.call('scriptTypeName',state,kind)
    message=c.call('pushScriptFormat',state,c.sym('expectedMessage'),expected,given)
    c.hold(s0=argument,s1=expected,s2=state,s3=c.sym('expectedMessage'))
    return c.run('scriptArgumentError',state,argument,message)


def typeError(c,state,argument,kind):
    name=c.call('scriptTypeName',state,kind)
    c.hold(s0=argument,s1=state)
    c.run('scriptExpectedError',state,argument,name)


def pushPosition(c,state,level):
    F=c.frame
    record=[F+4,F+8,F+0x14,F+0x20]
    if ask(c,'findCallInfo',state,level,F,edits=[[F+0x14,99]]):
        c.call('describeCall',state,c.sym('whereFields'),F,watch=record,edits=[[F+0x14,c.plan['line']],[F+0x20,0x6c2e6162]])
        line=signed(c,F+0x14)
        if line>0:
            c.call('pushScriptFormat',state,c.sym('whereMessage'),F+0x20,line,watch=record)
            return
    c.call('pushScriptKey',state,c.sym('noPositionText'),0)


# ---- metatables and libraries
def createNamed(c,state,name):
    c.call('pushScriptName',state,name,at=0)
    c.call('readScriptRaw',state,REGISTRY)
    if ask(c,'scriptTypeAt',state,-1,default=0):return 0
    c.call('scriptSetTop',state,-2)
    c.call('pushScriptTable',state)
    c.call('pushScriptName',state,name,at=1)
    c.call('copyScriptValue',state,-2,at=0)
    c.call('assignScriptRaw',state,REGISTRY,at=0)
    c.call('copyScriptValue',state,-1,at=1)
    c.call('pushScriptName',state,name,at=2)
    c.call('assignScriptRaw',state,REGISTRY,at=1)
    return 1


def pushNamed(c,state,name):
    c.call('pushScriptName',state,name)
    c.call('readScriptRaw',state,REGISTRY)


def checkNamed(c,state,index,name):
    if not ask(c,'pushScriptMetatable',state,index):return 0
    c.call('readScriptRaw',state,REGISTRY)
    found=ask(c,'scriptToText',state,-1)
    if found and ask(c,'compareLabelKey',found,name,default=0)==0:
        c.call('scriptSetTop',state,-2,at=1)
        return c.call('scriptUserData',state,index)
    c.call('scriptSetTop',state,-2,at=0)
    return 0


def pushField(c,state,index,name):
    if not ask(c,'pushScriptMetatable',state,index):return 0
    c.call('pushScriptName',state,name)
    c.call('readScriptRaw',state,-2)
    if ask(c,'scriptTypeAt',state,-1,default=6)==0:
        c.call('scriptSetTop',state,-3)
        return 0
    c.call('removeScriptValue',state,-2)
    return 1


def absolute(c,state,index):
    """Positive and registry indices stay. Others count from the top."""
    if index>0 or index<=REGISTRY:return index
    return I((ask(c,'scriptArgumentCount',state,default=9)+index+1)&MASK)


def callField(c,state,index,name):
    index=absolute(c,state,index)
    c.hold(s0=name,s1=index,s2=state)
    if not c.run('pushMetatableField',state,index,name):return 0
    c.call('copyScriptValue',state,index)
    c.call('callScript',state,1,1)
    return 1


def register(c,state,library,entry,captures):
    if library:
        c.call('pushScriptName',state,library,at=0)
        c.call('readScriptPair',state,GLOBALTABLE)
        if ask(c,'scriptTypeAt',state,-1,default=5)==0:
            c.call('scriptSetTop',state,-2,at=0)
            c.call('pushScriptTable',state)
            c.call('pushScriptName',state,library,at=1)
            c.call('copyScriptValue',state,-2,at=0)
            c.call('assignScriptPair',state,GLOBALTABLE,at=0)
        c.call('insertScriptValue',state,-(captures+1))
    while True:
        name=c.load(entry)
        if not name:break
        c.call('pushScriptName',state,name,at=2)
        for _ in range(captures):c.call('copyScriptValue',state,-(captures+1),at=1)
        c.call('pushScriptCallback',state,c.load(entry+4),captures)
        c.call('assignScriptPair',state,-(captures+3),at=1)
        entry+=8
    c.call('scriptSetTop',state,-captures-1,at=1)


# ---- counted tables
def pushCounts(c,state):
    c.call('readScriptIndex',state,REGISTRY,2)
    if ask(c,'scriptTypeAt',state,-1,default=5)==0:
        c.call('scriptSetTop',state,-2)
        c.call('pushScriptTable',state)
        c.call('copyScriptValue',state,-1,at=0)
        c.call('setScriptMetatable',state,-2)
        c.call('pushScriptKey',state,c.sym('modeKey'),6,at=0)
        c.call('pushScriptKey',state,c.sym('weakKeys'),1,at=1)
        c.call('assignScriptRaw',state,-3)
        c.call('copyScriptValue',state,-1,at=1)
        c.call('assignScriptIndex',state,REGISTRY,2)


def pushNumber(c,state,number):
    top=c.load(state+8)
    c.store(top,3)
    c.store(top+4,bits(number))
    c.store(state+8,c.load(state+8)+8)


def setCount(c,state,table,count):
    number=single(float(count))
    table=absolute(c,state,table)
    c.hold(s0=table,s1=state,s2=c.sym('infoName'),f20=number)
    c.call('pushScriptKey',state,c.sym('infoName'),1,at=0)
    c.call('readScriptRaw',state,table)
    if ask(c,'popScriptInteger',state,1)>=0:
        c.call('pushScriptKey',state,c.sym('infoName'),1,at=1,edits=[[state+8,c.data(STATE)+0x48]])
        c.run('pushScriptNumber',state,number,at=0)
        c.call('assignScriptRaw',state,table,at=0,watch=[state+8,c.data(STATE)+0x48,c.data(STATE)+0x4c,state+0xc])
    else:
        c.run('pushCountTable',state)
        c.call('copyScriptValue',state,table,edits=[[state+8,c.data(STATE)+0x50]])
        c.run('pushScriptNumber',state,number,at=1)
        c.call('assignScriptRaw',state,-3,at=1,watch=[state+8,c.data(STATE)+0x50,c.data(STATE)+0x54,state+0xc])
        c.call('scriptSetTop',state,-2)


def getCount(c,state,table):
    table=absolute(c,state,table)
    c.call('pushScriptKey',state,c.sym('infoName'),1)
    c.call('readScriptRaw',state,table,at=0)
    count=ask(c,'popScriptInteger',state,1,at=0)
    if count>=0:return count
    c.hold(s0=table,s1=state)
    c.run('pushCountTable',state)
    c.call('copyScriptValue',state,table)
    c.call('readScriptRaw',state,-2,at=1)
    count=ask(c,'popScriptInteger',state,2,at=1)
    if count>=0:return count
    count=1
    while True:
        c.call('readScriptIndex',state,table,count)
        if ask(c,'scriptTypeAt',state,-1,default=0)==0:break
        c.call('scriptSetTop',state,-2,at=0)
        count+=1
    c.call('scriptSetTop',state,-2,at=1)
    return count-1


# ---- text buffers
def fields(buffer):return [buffer+NEXT,buffer+PIECES,buffer+OWNER,buffer+BYTES]


def empty(c,buffer):
    text=buffer+BYTES
    size=(c.load(buffer+NEXT)-text)&MASK
    if not size:return 0
    c.call('pushScriptKey',c.load(buffer+OWNER),text,size,watch=fields(buffer),edits=[[buffer+PIECES,c.peek(buffer+PIECES)+c.plan['more']]])
    pieces=c.load(buffer+PIECES)
    c.store(buffer+NEXT,text)
    c.store(buffer+PIECES,pieces+1)
    return 1


def balance(c,buffer):
    if signed(c,buffer+PIECES)<2:return
    state=c.load(buffer+OWNER)
    joined=1
    total=ask(c,'scriptTextLength',state,-1,at=0,default=20,watch=fields(buffer))&MASK
    while True:
        size=ask(c,'scriptTextLength',state,-(joined+1),at=1,default=30,watch=fields(buffer),edits=pick(c,'shrink',lambda b:())(buffer))&MASK
        pieces=signed(c,buffer+PIECES)
        if pieces-joined+1<10 and size>=total:break
        total=(total+size)&MASK
        joined+=1
        if not joined<pieces:break
    c.call('joinScriptValues',state,joined,watch=fields(buffer))
    c.store(buffer+PIECES,c.load(buffer+PIECES)-joined+1)


def prepare(c,buffer):
    c.hold(s0=buffer)
    if c.run('emptyTextBuffer',buffer):c.run('balanceTextPieces',buffer)
    return buffer+BYTES


def append(c,buffer,text,count):
    for left in reversed(range(count&MASK)):
        c.hold(s0=left,s1=text,s2=buffer,s3=buffer+BYTES+1024,s4=left)
        if c.load(buffer+NEXT)>=buffer+BYTES+1024:c.run('prepareTextBuffer',buffer)
        place=c.load(buffer+NEXT)
        letter=c.load(text,1,True)
        c.store(buffer+NEXT,place+1)
        c.store(place,letter,1)
        text+=1


def finish(c,buffer):
    c.hold(s0=buffer)
    c.run('emptyTextBuffer',buffer)
    c.call('joinScriptValues',c.load(buffer+OWNER),c.load(buffer+PIECES),watch=fields(buffer))
    c.store(buffer+PIECES,1)


def copyBytes(c,to,source,count):
    """Ascending copy. Partial words at the start are merged into the aligned word around them."""
    left=I(count&MASK)
    def around(p):return b''.join(pack('<I',c.load((p&~3)+k)) for k in ((0,4) if p&3 else (0,)))[p&3:][:4]
    if left>=4:
        same=not (to^source)&3
        head=-(source if same else to)&3
        if head:
            data=pack('<I',c.load(source&~3))[source&3:] if same else around(source)
            old=pack('<I',c.load(to&~3))
            c.store(to&~3,int.from_bytes((old[:to&3]+data)[:4],'little'))
            to,source,left=to+head,source+head,left-head
        while left>=4:
            c.store(to,int.from_bytes(around(source),'little'))
            to,source,left=to+4,source+4,left-4
    for k in range(left):c.store(to+k,c.load(source+k,1,True),1)


def appendTop(c,buffer):
    state=c.load(buffer+OWNER)
    size=ask(c,'scriptTextLength',state,-1,watch=fields(buffer))&MASK
    place=c.load(buffer+NEXT)
    if size<=(1024-(place-buffer-BYTES))&MASK:
        text=c.call('scriptToText',state,-1,reply=c.data(SOURCE)+c.plan.get('skew',0),edits=[[buffer+NEXT,place+4]])
        c.run('copyImage',place,text,size)
        c.store(buffer+NEXT,c.load(buffer+NEXT)+size)
        c.call('scriptSetTop',state,-2,watch=fields(buffer))
    else:
        c.hold(s0=buffer,s1=place,s2=size,s3=state)
        if c.run('emptyTextBuffer',buffer):c.call('insertScriptValue',state,-2,watch=fields(buffer))
        c.store(buffer+PIECES,c.load(buffer+PIECES)+1)
        c.run('balanceTextPieces',buffer)


# ---- loading and running
def readFailure(c,state,index):
    name=c.call('scriptToText',state,index,reply=0x08b30000+c.index)
    number=c.load(c.call('errorNumber',reply=c.data(ERROR)))
    reason=c.call('errorText',number)
    c.call('pushScriptFormat',state,c.sym('readMessage'),name+1,reason)
    c.call('removeScriptValue',state,index)
    return 2


def loadText(c,state,text,size,label):
    chunk=c.local(0)
    c.store(chunk,text)
    c.store(chunk+4,size)
    return ask(c,'loadScript',state,c.sym('readTextChunk'),chunk,label,watch=[chunk,chunk+4,state+8,state+0xc])


def report(c,state,status):
    if not status:return
    c.call('pushScriptName',state,c.sym('alertName'))
    c.call('readScriptPair',state,GLOBALTABLE)
    if ask(c,'scriptTypeAt',state,-1,default=0)==6:
        c.call('insertScriptValue',state,-2)
        c.call('callScript',state,1,0)
    else:
        stream=c.load(c.load(c.sym('standardFiles'))+12)
        text=c.call('scriptToText',state,-2,edits=[[c.data(FILES)+12,c.data(LOG)+4]])
        c.call('writeFormat',stream,c.sym('lineMessage'),text)
        c.call('scriptSetTop',state,-3)


def runFile(c,state,name):
    status=ask(c,'loadScriptFile',state,name)
    return ask(c,'runLoadedScript',state,status)


def runChunk(c,state,text,size,label):
    c.hold(s0=state)
    status=c.run('loadScriptText',state,text,size,label)
    return ask(c,'runLoadedScript',state,status)


def runText(c,state,text):
    size=ask(c,'stringBytes',text)
    c.hold(s0=text,s1=state)
    return c.run('runScriptChunk',state,text,size,text)


MODELS.update(scriptArgumentError=argumentError,scriptExpectedError=expectedError,scriptTypeError=typeError,pushScriptPosition=pushPosition,
    createNamedMetatable=createNamed,pushNamedMetatable=pushNamed,checkNamedData=checkNamed,pushMetatableField=pushField,callMetatableField=callField,
    registerScriptLibrary=register,pushCountTable=pushCounts,pushScriptNumber=pushNumber,setElementCount=setCount,elementCount=getCount,
    emptyTextBuffer=empty,balanceTextPieces=balance,prepareTextBuffer=prepare,appendBufferText=append,finishTextBuffer=finish,appendTopText=appendTop,copyImage=copyBytes,
    reportReadFailure=readFailure,loadScriptText=loadText,reportScriptFailure=report,runScriptFile=runFile,runScriptChunk=runChunk,runScriptText=runText)


# ---- cases
TEXT=0x08b40010
def scene(*args,used=0,pieces=1,entries=0,name=0x08b11000,line=0,more=0,**plan):
    """Arguments after the state or buffer. `used` bytes and `pieces` describe the text buffer."""
    def make(c):
        c.plan={k:list(v) if type(v) is list else v for k,v in plan.items()}
        c.plan.update(name=name,line=line,more=more)
        state,buffer=c.data(STATE),c.data(BUFFER)
        c.poke(state+8,c.data(STATE)+0x40,c.data(STATE)+0x20)
        c.poke(state+0x40,*(0x46000000+0x101*k+c.index for k in range(8)))
        c.poke(buffer,buffer+BYTES+used,pieces,state)
        for k in range(entries):c.poke(c.data(LIST)+8*k,0x08b50001+16*k,0x08860000+0x40*k)
        c.poke(c.data(LIST)+8*entries,0,0x08870000)
        c.poke(c.data(ERROR),(2,-1)[c.index%2])
        c.poke(c.data(FILES),0x47000000,0x47000001,0x47000002,c.data(LOG))
        c.initial[c.sym('standardFiles')]=c.data(FILES)
        c.reg[8]=UNSET
        first=buffer if ARGS_OF[c.name]=='buffer' else state
        return (first,*(x(c) if callable(x) else x for x in args))
    return make


ARGS_OF={k:'buffer' if 'TextBuffer' in k or k in ('balanceTextPieces','appendBufferText','appendTopText') else 'state' for k in RETURNS}
def entries(c):return c.data(LIST)
def source(k):return lambda c:c.data(SOURCE)+k
NAME=0x08b60003
INDEX=(1,5,0,-1,-4,-9999,REGISTRY,GLOBALTABLE,-10005)
SCENES.update(
    scriptArgumentError=[scene(1,TEXT),scene(0,TEXT),scene(3,TEXT,name=0),scene(1,TEXT,compareLabelKey=[0]),scene(1,TEXT,compareLabelKey=[0],name=0),
        scene(2,TEXT,compareLabelKey=[0]),scene(2,TEXT,compareLabelKey=[0],name=0),scene(-0x80000000,TEXT,compareLabelKey=[0]),
        scene(4,TEXT,compareLabelKey=[-1],rename=[lambda F:[[F+4,0]]]),scene(1,TEXT,compareLabelKey=[0],rename=[lambda F:[[F+4,0x08b12340]]])],
    scriptExpectedError=[scene(1,NAME,scriptTypeAt=[0]),scene(2,NAME,scriptTypeAt=[-1],name=0),scene(1,NAME,scriptTypeAt=[8],compareLabelKey=[0])],
    scriptTypeError=[scene(1,5),scene(-2,3,compareLabelKey=[0],name=0),scene(1,-1,compareLabelKey=[0])],
    pushScriptPosition=[scene(1,findCallInfo=[0],line=5),scene(0,findCallInfo=[1],line=1),scene(2,findCallInfo=[-1],line=0),scene(3,findCallInfo=[1],line=-1),
        scene(-1,findCallInfo=[2],line=0x7fffffff)],
    createNamedMetatable=[scene(NAME),scene(NAME,scriptTypeAt=[5]),scene(NAME,scriptTypeAt=[-1])],
    pushNamedMetatable=[scene(NAME),scene(0)],
    checkNamedData=[scene(1,NAME,pushScriptMetatable=[0]),scene(2,NAME,pushScriptMetatable=[1]),scene(-1,NAME,pushScriptMetatable=[-1],scriptToText=[0]),
        scene(3,NAME,compareLabelKey=[1]),scene(4,NAME,compareLabelKey=[-1])],
    pushMetatableField=[scene(1,NAME,pushScriptMetatable=[0]),scene(-2,NAME,scriptTypeAt=[0]),scene(7,NAME,scriptTypeAt=[1]),scene(7,NAME,scriptTypeAt=[-1])],
    callMetatableField=[scene(i,NAME) for i in INDEX]+[scene(-2,NAME,pushScriptMetatable=[0]),scene(2,NAME,scriptTypeAt=[0])],
    registerScriptLibrary=[scene(0,entries,0),scene(0,entries,2,entries=1),scene(NAME,entries,0,entries=2),scene(NAME,entries,1,entries=3,scriptTypeAt=[0]),
        scene(NAME,entries,3,entries=2,scriptTypeAt=[-1]),scene(NAME,entries,-1,entries=1),scene(NAME,entries,4,scriptTypeAt=[0])],
    pushCountTable=[scene(),scene(scriptTypeAt=[0]),scene(scriptTypeAt=[-1])],
    setElementCount=[scene(i,n,popScriptInteger=[r],scriptTypeAt=[k]) for i,n,r,k in ((1,3,0,5),(-1,0,7,5),(REGISTRY,-5,-1,5),(-3,16777217,-1,0),
        (GLOBALTABLE,0x7fffffff,0x7fffffff,5),(-9999,-0x80000000,-0x80000000,0),(0,100,1,5))],
    elementCount=[scene(i,**k) for i,k in ((1,dict(popScriptInteger=[0])),(-1,dict(popScriptInteger=[12])),(REGISTRY,dict(popScriptInteger=[-1,4])),
        (-9999,dict(popScriptInteger=[-1,0],scriptTypeAt=[0])),(2,dict(popScriptInteger=[-1,-1])),(-2,dict(popScriptInteger=[-7,-9],scriptTypeAt=[5,3,4,0])),
        (GLOBALTABLE,dict(popScriptInteger=[-1,-1],scriptTypeAt=[0,-1,1,0])),(0,dict(popScriptInteger=[0x7fffffff])))],
    emptyTextBuffer=[scene(),scene(used=1),scene(used=1024,pieces=0),scene(used=77,pieces=9,more=1)],
    balanceTextPieces=[scene(pieces=n,**k) for n,k in ((0,{}),(1,{}),(-1,{}),(2,{}),(2,dict(scriptTextLength=[31])),(3,dict(scriptTextLength=[31,30,60])),
        (3,dict(scriptTextLength=[31,30,61])),(5,dict(scriptTextLength=[30,30])),(9,{}),(10,{}),(12,{}),(4,dict(scriptTextLength=[-1,0x7fffffff,3])),
        (6,dict(scriptTextLength=[90,1,1,1],shrink=[lambda b:(),lambda b:[[b+PIECES,3]]])),(3,dict(scriptTextLength=[0,0])))],
    prepareTextBuffer=[scene(),scene(used=5),scene(used=1024,pieces=4,scriptTextLength=[50,20,80])],
    appendBufferText=[scene(source(0),0),scene(source(1),1),scene(source(2),7,used=3),scene(source(0),3,used=1021),scene(source(3),4,used=1022,pieces=0),
        scene(source(5),2,used=1024,pieces=10),scene(source(4),3,used=1023,pieces=3,scriptTextLength=[99,1,1,1])],
    finishTextBuffer=[scene(),scene(used=9,pieces=0),scene(used=1000,pieces=3,more=2),scene(pieces=0)],
    appendTopText=[scene(scriptTextLength=[0]),scene(scriptTextLength=[1020]),scene(scriptTextLength=[1024]),scene(scriptTextLength=[1025]),
        scene(used=1000,scriptTextLength=[24]),scene(used=1000,scriptTextLength=[25,30,40]),scene(used=8,pieces=2,scriptTextLength=[-1,2,1,9]),
        scene(used=1024,scriptTextLength=[0]),scene(used=3,skew=3,scriptTextLength=[90]),scene(used=2,skew=1,scriptTextLength=[37]),
        scene(used=1,skew=1,scriptTextLength=[4]),scene(used=5,skew=2,scriptTextLength=[3]),scene(used=4,skew=4,scriptTextLength=[31]),scene(used=8,skew=12,scriptTextLength=[70]),
        scene(used=7,skew=0,scriptTextLength=[4]),scene(used=16,skew=4,scriptTextLength=[115]),scene(used=1024,pieces=0,scriptTextLength=[1])],
    reportReadFailure=[scene(1),scene(-1)],
    loadScriptText=[scene(TEXT,0,NAME,loadScript=[0]),scene(TEXT+1,55,0,loadScript=[3])],
    reportScriptFailure=[scene(0),scene(1),scene(-1,scriptTypeAt=[6]),scene(4,scriptTypeAt=[5])],
    runScriptFile=[scene(NAME,loadScriptFile=[0],runLoadedScript=[0]),scene(0,loadScriptFile=[2],runLoadedScript=[2])],
    runScriptChunk=[scene(TEXT,12,NAME,loadScript=[0],runLoadedScript=[1]),scene(TEXT,0,0,loadScript=[-3],runLoadedScript=[-3])],
    runScriptText=[scene(TEXT,stringBytes=[8],loadScript=[0],runLoadedScript=[0]),scene(TEXT+3,stringBytes=[0],loadScript=[4],runLoadedScript=[4])])



PLAN=[(name,len(scenes))for name,scenes in SCENES.items()]
# Only these additional fixtures script a service-side memory edit.
# Expectations and observer encoding still come from the original model and recorder.
def extra_buffer_scene(make,service,field,delta):
    def setup(c):
        args=make(c)
        record=c.call
        def answers(name,*argv,**options):
            if name==service:
                address=c.data(BUFFER)+field
                assert not options.get('edits')
                options['edits']=[[address,c.peek(address)+delta]]
            return record(name,*argv,**options)
        c.call=answers
        return args
    return setup

EXTRA_SCENES=[
    ('reportScriptFailure',scene(1,scriptTypeAt=[7])),
    ('runScriptFile',scene(NAME,loadScriptFile=[0],runLoadedScript=[1])),
    ('runScriptText',scene(TEXT,stringBytes=[8],loadScript=[0],runLoadedScript=[1])),
    ('balanceTextPieces',extra_buffer_scene(scene(pieces=3,scriptTextLength=[3,4]),'joinScriptValues',PIECES,2)),
    # Offset 12 on both sides, a leading word and full 64 and 16 byte vector paths.
    ('appendTopText',extra_buffer_scene(scene(used=0,skew=12,scriptTextLength=[100]),'scriptTextLength',NEXT,16)),
]
ORIGINAL_ROWS=sum(count for name,count in PLAN)
for extra_name,extra_scene in EXTRA_SCENES:
    assert extra_name in SCENES
    PLAN.append((extra_name,1))
    SCENES[extra_name].append(extra_scene)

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
        # Additional scene per selected root, always after the complete original sequence.
        if n>=ORIGINAL_ROWS:
            assert name==EXTRA_SCENES[n-ORIGINAL_ROWS][0]
            k=len(SCENES[name])-1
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
