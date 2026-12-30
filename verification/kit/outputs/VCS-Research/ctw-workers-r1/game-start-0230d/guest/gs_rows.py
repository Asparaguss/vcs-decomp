"""Game start oracle: the ordered subsystem calls of a new game and of a restart.

Every called subsystem is modeled at its exact call site. The float setter runs as original code.
Observers watch the words that the two functions store, so the place of each store in the sequence
is checked as well. Scripted edits replace or clear service pointers between their uses.
"""
import functools, struct, sys
from gs_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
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
PREFIX='gs'
UNIT='game_start'
ABOUT="""Game start oracle: the ordered subsystem calls of a new game and of a restart.

Every called subsystem is modeled at its exact call site. The float setter runs as original code.
Observers watch the words that the two functions store, so the place of each store in the sequence
is checked as well. Scripted edits replace or clear service pointers between their uses."""
CONTROLS='Accepted sprite definition and service addresses of checkpoint 0230.'
TAG=0x5e5a4001
PLAIN='''clearHalf_08932c94 clearHalf_08990b50 clearHalf_08a35524 clearLoadingProgress clearPositionTables clearRecords_0882766c
    clearRecords_0893f9b8 clearRecords_0897fe60 clearRecords_089cf18c clearRecords_089edee8 clearRecords_08ab4b00 clearStatistics clearTimerSlots
    clearByte_08990b60 clearDisplays createFakePlanes createObjectPools createRadarService createService_08b657e8 createService_08b65b0c
    createService_08b671d4 empty_08ab043c fillPoints_088b9d3c fillZoneModels findTrafficLights forward_0886a6b4 forward_0897f7fc initMessages
    initReferences initSkidmarks loadCloudTextures loadCoronaTextures loadLeafTextures loadMarkerTextures loadParticleSprites loadShadowTextures
    processScripts registerModels_0895ca94 registerModels_0896fd74 releaseArrays_0895d300 requestInitialPedestrians requestInitialWeapons
    resetCameraCollision resetCount_08b3e27c resetCounters_089c7248 resetGameTimer resetGenerators resetMessageQueue resetPartConditions
    resetParticleRecords resetRecords_08a8606c resetState_088919fc resetState_088abc44 resetState_0896ce30 resetTables_08a40afc resetTrafficCounts
    resetTrafficState resetTransition resetVehicles startMainScript startPoolSelection chooseSplash'''.split()
SERVICE={**{k:[] for k in PLAIN},**dict(attachCamera=['opaque','ptr'],clearEmpireHud=['ptr'],clearSceneInput=['ptr','u32'],collectPlacedObjects=['opaque'],
    controllerForPlayer=['u32'],copyTextureName=['opaque','ptr'],drainStreaming=['u32'],empty_08ad3598=['u32'],empty_08ad35a0=['u32'],enterArea=['opaque'],
    initGameCamera=['opaque'],leaf_089606d0=['opaque'],loadRadarIcons=['ptr'],prepareScripts=['u8'],processCamera=['opaque'],resetGameClock=['u32'],
    resetHudAfterLoad=['ptr'],resetRadar=['ptr'],resetSceneObjects=['ptr'],setTransitionMode=['opaque','u32'],showLoadingStep=['opaque','opaque','nullable','u32'])}
REAL=dict(writeFloat_08975d44=(0,1))
# The camera position, an offset from the relocated camera address.
DERIVED=(0x08bc7e30+0x30,)
CAPACITY=100
LENGTH,SP,DATA=0x6000,0x5f00,0x5000
AREA,LIMIT=0x08c00000,0x08e00000
THUNK=0x08e00000
WRAPPERS=THUNK+0x18000
GLOBAL_WORDS=[0x08bb4020,0x08bb3460,0x08bb343c,0x08bb3438,0x08bb3448,0x08bb3b44,0x08bb194c,0x08bb3bd8,0x08bb3bdc,0x08bb01b8,0x08bb2dd0,0x08bb3c10,0x08bb3e44,0x08badb10]
ARGS=dict(startGame=['ptr'],restartGame=['u32'])
RETURNS=dict(startGame='s32',restartGame='s32')
CONTRACT=dict(replies=dict(controllerForPlayer='ptr',chooseSplash='ptr',prepareScripts='s32'),edits={})


FRAMES={
    'restartGame':(32, ((19, 12), (16, 0), (17, 4), (18, 8), (31, 16))),
    'startGame':(32, ((16, 0), (17, 4), (18, 8), (19, 12), (20, 16), (21, 20), (31, 24))),
    'writeFloat_08975d44':(0, ()),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


RECORDS=dict(service_08bb3460=0,service_08bb343c=0x40,service_08bb3438=0x80,sceneManager=0xc0)
CREATE=dict(service_08bb3460='createService_08b671d4',service_08bb343c='createRadarService',service_08bb3438='createService_08b657e8',
    sceneManager='createService_08b65b0c')
CAMERA,SPARE,PADS,SPLASH,PATH=0x100,0x140,0x180,0x1c0,0x200
DEPTHS={k:FRAMES[k][0] for k in RETURNS}


def go(c,names,**more):
    """Calls without arguments, in order. Each one sees the words that the function stores itself."""
    for name in names.split():c.call(name,watch=c.words,**more)


def service(c,name,at=None):
    place=c.sym(name)
    if not c.load(place):c.call(CREATE[name],at=at,watch=[place,*c.words[:3]],edits=[[place,c.data(RECORDS[name])]])
    return c.load(place)


def title(c,text,at,splash=0):
    c.call('showLoadingStep',c.sym('loadingTitleText'),c.sym(text),splash,0,at=at,watch=c.words)


def splash(c,at):return c.call('chooseSplash',at=at,reply=c.data(SPLASH)+16*at,watch=c.words)


def camera(c):
    """The camera setup replaces the pointer that is attached next."""
    view=c.sym('captionCamera')
    c.call('initGameCamera',view,watch=c.words,edits=[[c.sym('spriteCamera'),c.data(CAMERA)+4*c.variant]])
    c.call('attachCamera',view,c.load(c.sym('spriteCamera')),watch=c.words)


def pads(c):
    for k in range(2):
        pad=c.call('controllerForPlayer',k,at=k,reply=c.data(PADS)+4*k+8*(c.variant%3),watch=c.words)
        c.call('clearSceneInput',pad,1,at=k,watch=c.words)


def limits(c):
    c.run('writeFloat_08975d44',120.0)


def start(c,path):
    s=c.plan
    loaded=0
    lock=c.sym('escapeStreamLock')
    c.words=[c.sym('collisionArea'),c.sym('D_08bb194c'),c.sym('currentPlayerIndex'),c.sym('D_08bb3bdc')]
    go(c,'clearLoadingProgress')
    c.call('copyTextureName',c.sym('startDataPath'),path,watch=c.words)
    go(c,'createObjectPools')
    c.store(c.sym('collisionArea'),1)
    c.store(c.sym('D_08bb194c'),0)
    title(c,'setupVariablesText',0,splash(c,0))
    go(c,'resetTransition initReferences')
    camera(c)
    go(c,'clearHalf_08932c94 releaseArrays_0895d300 resetPartConditions resetCameraCollision resetCount_08b3e27c clearDisplays initMessages')
    c.call('clearEmpireHud',service(c,'service_08bb3460'),watch=c.words)
    go(c,'''resetMessageQueue clearHalf_08990b50 clearPositionTables resetState_088919fc loadCoronaTextures loadParticleSprites
        resetTrafficState clearTimerSlots resetGenerators fillPoints_088b9d3c''')
    c.call('leaf_089606d0',c.sym('playerTable'),watch=c.words)
    limits(c)
    c.store(c.sym('D_08bb3bdc'),bits(500.0))
    title(c,'setupStreamingText',1)
    c.call('drainStreaming',0,at=0,watch=c.words)
    go(c,'resetVehicles requestInitialPedestrians')
    c.call('drainStreaming',0,at=1,watch=c.words)
    c.call('drainStreaming',0,at=2,watch=c.words)
    go(c,'clearRecords_08ab4b00 clearRecords_0897fe60 requestInitialWeapons')
    c.call('drainStreaming',0,at=3,watch=c.words)
    go(c,'startPoolSelection')
    title(c,'setupVariablesText',2)
    c.call('resetRadar',service(c,'service_08bb343c',0),watch=c.words,edits=[[c.sym('service_08bb343c'),c.data(SPARE) if s['radar2'] else 0]])
    c.call('loadRadarIcons',service(c,'service_08bb343c',1),watch=c.words)
    go(c,'resetTables_08a40afc')
    title(c,'setupTrafficLightsText',3)
    go(c,'findTrafficLights')
    title(c,'setupVariablesText',4)
    go(c,'resetCounters_089c7248')
    c.store(c.sym('currentPlayerIndex'),0,1)
    go(c,'loadShadowTextures loadMarkerTextures initSkidmarks clearRecords_089cf18c clearRecords_0882766c')
    c.call('collectPlacedObjects',c.sym('storage_08c65bb0'),watch=c.words)
    title(c,'loadScriptsText',5)
    c.call('resetGameClock',1000,watch=c.words)
    go(c,'clearStatistics resetState_0896ce30')
    flag=c.sym('loadSaveOnStart')
    if not c.load(lock,1):
        loaded=c.call('prepareScripts',c.load(flag,1),reply=s['loaded'],watch=[flag&~3,*c.words[1:]],edits=[[flag&~3,0xa5a5a5a5]])
        c.store(flag,0,1)
    c.call('fillZoneModels',watch=[flag&~3,lock&~3,*c.words[2:]],edits=[[lock&~3,(c.peek(lock&~3)&~255)|s['lock2']]])
    title(c,'setupVariablesText',6)
    go(c,'''clearRecords_089edee8 registerModels_0896fd74 registerModels_0895ca94 clearHalf_08a35524 loadLeafTextures loadCloudTextures
        resetState_088abc44 clearRecords_0893f9b8 resetRecords_08a8606c forward_0886a6b4''')
    title(c,'positionObjectsText',7)
    title(c,'vehiclePathsText',8)
    go(c,'createFakePlanes forward_0897f7fc clearByte_08990b60')
    title(c,'startScriptText',9,splash(c,1))
    if not c.load(lock,1):
        go(c,'startMainScript')
        title(c,'processScriptsText',10)
        go(c,'processScripts')
        title(c,'processCameraText',11)
        c.call('processCamera',c.sym('captionCamera'),watch=c.words)
        title(c,'cameraSceneText',12)
        c.call('enterArea',c.sym('captionCamera')+0x30,watch=c.words,edits=[[c.sym('collisionArea'),0x4400+c.index]])
    title(c,'loadSceneText',13)
    c.words[1]=c.sym('D_08bb3c10')
    c.store(c.words[1],c.load(c.sym('collisionArea')))
    pads(c)
    c.call('setTransitionMode',c.sym('service_08bb3bb8'),1,watch=c.words)
    return loaded


def restart(c,save):
    s=c.plan
    save&=255
    loaded=0
    lock=c.sym('escapeStreamLock')
    c.words=[c.sym('D_08bb3e44'),c.sym('D_08bb194c'),c.sym('currentPlayerIndex'),c.sym('D_08bb3bdc')]
    c.call('resetGameClock',1000,watch=c.words)
    go(c,'resetTransition')
    camera(c)
    go(c,'clearHalf_08932c94 resetPartConditions clearDisplays initMessages')
    c.call('clearEmpireHud',service(c,'service_08bb3460'),watch=c.words)
    go(c,'clearPositionTables')
    c.store(c.sym('D_08bb3e44'),0,1)
    c.call('resetHudAfterLoad',service(c,'service_08bb3438'),watch=c.words)
    c.call('resetRadar',service(c,'service_08bb343c'),watch=c.words)
    go(c,'resetTrafficCounts')
    limits(c)
    c.store(c.sym('D_08bb3bdc'),bits(500.0))
    c.call('resetSceneObjects',service(c,'sceneManager'),watch=c.words)
    c.call('empty_08ad3598',0,watch=c.words)
    c.call('empty_08ad35a0',1,at=0,watch=c.words)
    c.call('empty_08ad35a0',2,at=1,watch=c.words)
    c.call('drainStreaming',0,watch=c.words)
    c.store(c.sym('D_08bb194c'),0)
    go(c,'clearRecords_0897fe60 resetTables_08a40afc resetCounters_089c7248')
    c.call('leaf_089606d0',c.sym('playerTable'),watch=c.words)
    c.store(c.sym('currentPlayerIndex'),0,1)
    go(c,'clearRecords_089cf18c clearRecords_0882766c')
    if not c.load(lock,1):go(c,'clearStatistics')
    c.call('collectPlacedObjects',c.sym('storage_08c65bb0'),watch=c.words,edits=[[lock&~3,(c.peek(lock&~3)&~255)|s['lock2']]])
    if not c.load(lock,1):loaded=c.call('prepareScripts',save,reply=s['loaded'],watch=c.words)
    go(c,'''fillZoneModels resetGameTimer resetGenerators clearRecords_089edee8 registerModels_0895ca94 clearHalf_08a35524 clearTimerSlots''')
    if not save:go(c,'resetState_0896ce30')
    go(c,'''resetState_088abc44 clearRecords_0893f9b8 resetRecords_08a8606c releaseArrays_0895d300 resetParticleRecords registerModels_0896fd74
        createFakePlanes empty_08ab043c''')
    pads(c)
    return loaded


MODELS.update(startGame=start,restartGame=restart,writeFloat_08975d44=lambda c,x:c.store(c.sym('D_08badb10'),bits(x)))


# ---- cases
def scene(argument,lock,lock2,loaded=1,missing='',radar2=True):
    """Services named in `missing` do not exist yet: e empire, r radar, h HUD, s scenes."""
    def make(c):
        c.plan=dict(lock2=lock2,loaded=loaded,radar2=radar2)
        c.set('escapeStreamLock',lock,1)
        c.set('loadSaveOnStart',(0,1,0x80,0xff)[c.index%4],1)
        for letter,name in zip('erhs',RECORDS):c.set(name,0 if letter in missing else c.data(RECORDS[name])+0x10)
        c.set('spriteCamera',c.data(SPARE)+0x20)
        return (c.data(PATH)+4*argument if c.name=='startGame' else argument),
    return make


SCENES.update(
    startGame=[scene(0,0,0),scene(1,0,1,-1),scene(2,1,0,7),scene(3,0xff,0x80,7),scene(4,0,0,0,'e'),scene(5,0,0,0x7fffffff,'r'),
        scene(6,2,0,3,'er',False),scene(7,0,0x40,-0x80000000,'erhs',False),scene(8,0x80,1,5,'',False)],
    restartGame=[scene(0,0,0),scene(1,0,0,-1),scene(0x100,0,1,9),scene(0x1ff,1,0,2),scene(0,1,1,4),scene(0xffffffff,0x80,0,0x7fffffff),
        scene(0x80,0,0xff,6,'e'),scene(2,0,0,0,'r'),scene(0xffffff00,0,0,12,'h'),scene(3,1,0,13,'s'),scene(0,0,0,-2,'erhs')])



PLAN=[(name,len(scenes))for name,scenes in SCENES.items()]
# Only these additional fixtures supply distinct controller responses.
# The real provider at 0898b428 uses 216 bytes per controller.
def extra_controller_scene(make,area=None):
    def setup(c):
        args=make(c)
        record=c.call
        def answers(name,*argv,**options):
            if name=='controllerForPlayer' and argv==(1,):
                options['reply']=c.data(PADS)+216+8*(c.variant%3)
            if name=='enterArea' and area is not None:
                options['edits']=[[c.sym('collisionArea'),area]]
            return record(name,*argv,**options)
        c.call=answers
        return args
    return setup

EXTRA_SCENES=[
    ('restartGame',extra_controller_scene(scene(1,0,0x80,5))),
    ('startGame',extra_controller_scene(scene(3,0,0),area=0xa53142f0)),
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
