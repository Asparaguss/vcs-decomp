"""HUD timer oracle: minute and second text, map icon row and the plain label row.

Rectangle, tint, icon, font scale and font height routines run as original code, so every single
precision argument ends up in checked memory. Text, services, labels and drawing are modeled at
their exact call sites. Service words are created or cleared by scripted edits to expose stale pointers.
"""
import functools, struct, sys
from ht_inputs import (BASE,BASES,GP,SYMBOLS,TARGETS,DEPEND,BOUND,ROOT,AUX,LITERALS,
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
PREFIX='ht'
UNIT='hud_timer'
ABOUT="""HUD timer oracle: minute and second text, map icon row and the plain label row.

Rectangle, tint, icon, font scale and font height routines run as original code, so every single
precision argument ends up in checked memory. Text, services, labels and drawing are modeled at
their exact call sites. Service words are created or cleared by scripted edits to expose stale pointers."""
CONTROLS='Accepted sprite, label service and session definitions of checkpoint 0230.'
TAG=0x5e5a2001
SERVICE=dict(formatPath=['ptr','opaque','u32','u32'],createService_08b657e8=[],selectFont_089bb298=['ptr'],readByte_089baa68=['ptr'],
    setFontTint=['ptr'],widenLabel=['ptr','ptr'],readWord_08adc734=['opaque'],readWord_08adc774=['opaque'],createRadarService=[],
    drawIcon=['ptr','ptr','ptr'],resetFont=[],setJustification=['u32'],writeWord_08b0c498=['u32'],drawLabel=['ptr','u32','s32','ptr','ptr','u32'],
    setFontFlag=['u32'],labelLength=['ptr','u32','u32','ptr','u32'],setFontBox=['ptr'],reserveObject_08abe278=['u32'],
    initLabelService=['ptr'],resolveLabel=['nullable','opaque'],printHudLabel=['ptr','u32','u32'])
REAL=dict(makeRect=(1,4),initRect=(1,4),radarTint=(5,0),drawMapIcon=(6,2),setFontScale=(0,1),writeFloat_08974134=(1,1),fontHeight=(0,0),
    readFloat_08b0c554=(0,0),code_08b0c55c=(0,0),currentFramedFont=(0,0),readWord_08b0c4a0=(0,0),identity_0897385c=(1,0),readHalf_08afd780=(1,0))
# Entry twelve of the icon table, reached by index from its relocated address.
DERIVED=(0x08b8a658+48,)
CAPACITY=20
LENGTH,SP,DATA=0x4000,0x3f80,0x1400
AREA,LIMIT=0x08c00000,0x08f00000
THUNK=0x08900000
WRAPPERS=THUNK+0x8000
GLOBAL_WORDS=[0x08bb3438,0x08bb343c,0x08baf748,0x08bb01b8,0x08b8a688,0x08bb2510,0x08bb2514,0x08bb251c,
    *(0x08be37e0+4*k for k in range(4)),*(0x08bde030+4*k for k in range(4))]
ARGS=dict(drawHudTimer=['u32','ptr'])
RETURNS=dict(drawHudTimer='void')
CONTRACT=dict(replies=dict(readByte_089baa68='u8',labelLength='s32',reserveObject_08abe278='nullable',resolveLabel='ptr',readWord_08adc734='s32',readWord_08adc774='s32'),edits={})


FRAMES={
    'drawHudTimer':(80, ((17, 60), (18, 64), (120, 40), (122, 44), (124, 48), (126, 52), (16, 56), (19, 68), (31, 72))),
    'code_08b0c55c':(16, ((31, 0),)),
    'currentFramedFont':(16, ((31, 0),)),
    'drawMapIcon':(64, ((17, 24), (18, 28), (16, 20), (22, 44), (19, 32), (20, 36), (21, 40), (23, 48), (31, 52))),
    'fontHeight':(16, ((120, 0), (31, 4))),
    'identity_0897385c':(0, ()),
    'initRect':(0, ()),
    'makeRect':(0, ()),
    'radarTint':(0, ()),
    'readFloat_08b0c554':(0, ()),
    'readHalf_08afd780':(0, ()),
    'readWord_08b0c4a0':(0, ()),
    'setFontScale':(16, ((31, 0),)),
    'writeFloat_08974134':(0, ()),
}


from struct import pack
MODELS,SCENES={},{}


def I(x):return (x^0x80000000)-0x80000000


import math
HUD,OTHER,RADAR,FONTS,FONT,LABELS,TEXT,COLOR,ICON=0,0x40,0x100,0x1c00,0x1c40,0x1d40,0x1d80,0x1dc0,0x1de0
KIND,ENTRIES=12,75
# The icon routine has the largest nested frame.
DEPTHS={'drawHudTimer':FRAMES['drawHudTimer'][0]+FRAMES['drawMapIcon'][0]}


# ---- original routines that execute in the guest
def rect(c,box,a,b,x,y):
    c.store(box,bits(a))
    c.store(box+12,bits(b))
    c.store(box+8,bits(x))
    c.store(box+4,bits(y))
    return box


def tint(c,out,r,g,b,a):
    for k,v in enumerate((r,g,b,a)):c.store(out+k,v,1)
    return out


def corners(box):return [box,box+4,box+8,box+12]


def mapIcon(c,radar,kind,x,y,alpha,r,g,b):
    box=c.local(0)
    c.run('initRect',box,single(x-6),single(y-6),single(x+6),single(y+6))
    sprite=c.load(c.sym('radarIconTable')+4*kind)
    color=c.run('radarTint',c.local(16),r,g,b,alpha)
    c.call('drawIcon',sprite,box,color,watch=corners(box))
    # Only while the map collects its legend does the icon join the list.
    if not c.load(radar+0x1ac3,1):return
    shown=[c.load(radar+8+8*k,2,True)==kind for k in range(ENTRIES)]
    if not any(shown):
        count=c.load(radar+0x264,2)
        c.store(radar+8+8*count,kind,2)
        c.store(radar+0x264,count+1,2)


def fontScale(c,size):
    c.store(c.sym('D_08bb251c'),bits(size))
    index=c.run('readWord_08b0c4a0')
    font=c.load(c.load(c.sym('activeFonts'))+4*index)
    c.run('writeFloat_08974134',font,value(c.load(c.sym('D_08bb251c'))))


def height(c):
    size=c.run('readFloat_08b0c554')
    lines=c.run('code_08b0c55c')
    return -float(math.floor(-single(float(lines)*size)))


def halfOfFont(c):return c.run('readHalf_08afd780',c.run('currentFramedFont'))


def currentFont(c):
    index=c.run('readWord_08b0c4a0')
    return c.run('identity_0897385c',c.load(c.load(c.sym('activeFonts'))+4*index))


# ---- the credited function
def ready(c,name,create,made,at=None):
    """A service pointer that is created on demand and then read again."""
    word_=c.sym(name)
    if not c.load(word_):c.call(create,at=at,edits=[[word_,made]],watch=[word_]*4)
    return c.load(word_)


def drawTimer(c,milliseconds,color):
    s=c.plan
    milliseconds&=MASK
    text,line=c.sym('archivePath'),c.sym('lineLeft')
    F=c.frame
    hud=c.sym('service_08bb3438')
    state=[hud,c.sym('service_08bb343c'),c.sym('labelService'),text]
    c.call('formatPath',text,c.sym('timeFormat'),milliseconds//60000,milliseconds%60000//1000,edits=[[text,0x303a3030+c.index],[text+4,0x3a]],watch=state)
    first=ready(c,'service_08bb3438','createService_08b657e8',c.data(HUD),0)
    c.call('selectFont_089bb298',first,watch=state,edits=[[hud,s['hud2']]])
    for k in range(4):c.store(F+k,c.load(color+k,1),1)
    second=ready(c,'service_08bb3438','createService_08b657e8',c.data(OTHER),1)
    c.store(F+3,c.call('readByte_089baa68',second,reply=s['alpha'],watch=state),1)
    c.call('setFontTint',F,at=0,watch=[F,*state[:3]])
    c.call('widenLabel',text,line,watch=[text,text+4,line,hud],edits=[[line,0x300030+c.index],[line+4,0x3a]])
    if c.load(c.sym('escapeStreamLock'),1):iconRow(c,s,F,line)
    else:labelRow(c,s,F,line)


def iconRow(c,s,F,line):
    session=c.sym('storage_08bc8fc0')
    down=0
    if c.call('readWord_08adc734',session,at=0,reply=s['kinds'][0])==9 or c.call('readWord_08adc734',session,at=1,reply=s['kinds'][1])==7:
        down=23
        if c.call('readWord_08adc774',session,reply=s['limit'])>0:down=53
    radar=ready(c,'service_08bb343c','createRadarService',c.data(RADAR))
    c.hold(s0=line,s1=session,s2=down)
    c.run('drawMapIcon',radar,KIND,423.0,float(down+69),255,255,255,0)
    c.call('resetFont',watch=corners(line))
    c.call('setJustification',1)
    c.call('writeWord_08b0c498',1)
    c.run('setFontScale',value(0x3f0f5c29))
    box=c.run('makeRect',F+8,440.0,5.0,475.0,272.0,at=0)
    for k,v in enumerate((255,255,0,255)):c.store(F+4+k,v,1)
    c.call('drawLabel',line,0,down+63,F+4,box,1,watch=corners(box))


def labelRow(c,s,F,line):
    c.call('setFontFlag',0,at=0)
    box=c.run('makeRect',F+24,0.0,0.0,478.0,270.0,at=1)
    width=c.call('labelLength',line,0,0,box,1,reply=s['width'],watch=corners(box))+4
    c.call('setFontFlag',1,at=1)
    right=single(475.0-single(float(I(width&MASK))))
    c.hold(f20=100.0)
    c.run('makeRect',box,0.0,100.0,right,single(c.run('fontHeight',at=0)+100.0),at=2)
    c.call('setFontBox',box,at=0,watch=corners(box))
    service=c.sym('labelService')
    if not c.load(service):
        made=c.call('reserveObject_08abe278',0x994,reply=s['labels'])
        if made:c.call('initLabelService',made,edits=[[made&MASK,0x1ab31]])
        c.store(service,made)
    label=c.call('resolveLabel',c.load(service),c.sym('timeLabel'),reply=c.data(TEXT),edits=[[c.sym('D_08bb251c'),bits(s['scale2'])]])
    c.call('printHudLabel',label,0,0,at=0,watch=[F,*corners(box)[1:]])
    c.call('setFontTint',F,at=1,watch=[F,F+24,F+28,F+32])
    c.call('setFontFlag',0,at=2)
    c.run('makeRect',box,0.0,100.0,475.0,single(c.run('fontHeight',at=1)+100.0),at=3)
    c.call('setFontBox',box,at=1,watch=corners(box))
    c.call('printHudLabel',line,0,0,at=1,watch=corners(line))


MODELS.update(drawHudTimer=drawTimer,makeRect=rect,initRect=rect,radarTint=tint,drawMapIcon=mapIcon,setFontScale=fontScale,fontHeight=height,
    writeFloat_08974134=lambda c,font,size:c.store(font+0x20,bits(size)),readFloat_08b0c554=lambda c:value(c.load(c.sym('D_08bb251c'))),
    code_08b0c55c=halfOfFont,currentFramedFont=currentFont,readWord_08b0c4a0=lambda c:c.load(c.sym('D_08bb2514')),
    identity_0897385c=lambda c,p:p,readHalf_08afd780=lambda c,p:c.load(p+6,2))


# ---- cases
def scene(ms,lock,**change):
    def make(c):
        n=c.index
        s=dict(hud=True,hud2=c.data(OTHER) if n%2 else c.data(HUD),alpha=(0,0x7f,0x80,0xff)[n%4],kinds=(9,0),limit=1,radar=True,seen=0,count=n%7,
               collect=(1,0x80,0xff)[n%3],labels=c.data(LABELS),live=True,width=40+n,half=11+n,scale=1.0,scale2=0.75)
        s.update(change)
        if s['hud2'] is None:s['hud2']=0
        if s['labels'] is None:s['labels']=0
        c.plan=s
        c.set('service_08bb3438',c.data(HUD) if s['hud'] else 0)
        c.set('service_08bb343c',c.data(RADAR) if s['radar'] else 0)
        c.set('labelService',c.data(LABELS)+0x20 if s['live'] else 0)
        c.set('escapeStreamLock',lock,1)
        c.initial[c.sym('radarIconTable')+48]=c.data(ICON)
        c.poke(c.data(RADAR),0x61000000+n,0x62000000+n)
        for k in range(ENTRIES):c.poke(c.data(RADAR)+8+8*k,0x7700000d+(k<<16 if k<9 else 0)+(0x8000 if k%5==1 else 0),0x63000000+k)
        if s['seen']:c.poke(c.data(RADAR)+8+8*(s['seen']-1),0x7700000c)
        c.poke(c.data(RADAR)+0x264,0x55660000+s['count'])
        c.poke(c.data(RADAR)+0x1ac0,s['collect']<<24|0x010203)
        index=n%4
        c.set('activeFonts',c.data(FONTS))
        c.set('D_08bb2514',index)
        c.set('D_08bb251c',bits(s['scale']))
        c.poke(c.data(FONTS),*(c.data(FONT)+0x40*k for k in range(4)))
        for k in range(4):c.poke(c.data(FONT)+0x40*k,0x64000000+k,(s['half'] if k==index else 0x3e8+k)<<16|0x1234,*(0x65000000+k+j for j in range(14)))
        c.poke(c.data(COLOR),(0x10203040+0x8f0b1d17*n)&MASK)
        return ms&MASK,c.data(COLOR)
    return make


SCENES['drawHudTimer']=[
    # Icon row: time limits, game types, service creation and the legend list.
    scene(0,1),scene(999,1,kinds=(8,7),limit=0),scene(1000,0xff,kinds=(7,7),limit=-1),scene(59999,1,kinds=(8,3)),
    scene(60000,0x80,kinds=(7,9),radar=False),scene(61001,1,kinds=(0,7),limit=0x7fffffff,hud=False),scene(3599999,1,limit=-0x80000000,hud2=None),
    scene(0x7fffffff,1,kinds=(-9,-7),hud=False,hud2=None,radar=False),scene(0x80000000,2,seen=1),scene(0xffffffff,1,seen=75,count=74),
    scene(0xffffffff-59999,1,count=74),scene(75432,1,collect=0),scene(12345,1,collect=0,seen=3),scene(600000,1,seen=38,count=0,limit=2),
    # Plain row: text widths, label service creation, font heights and rounding.
    scene(0,0),scene(59999,0,live=False),scene(60000,0,live=False,labels=None,hud=False),scene(119999,0,width=0,half=0),scene(5999999,0,width=-4,scale=0.56),
    scene(0x80000001,0,width=-5,hud2=None),scene(0xfffffffe,0,width=0x1000003,half=65535,scale=1.5),scene(4294967000,0,width=471,half=13,scale=0.3333333432674408,scale2=2.25),
    scene(90000,0,width=0x7ffffffb,half=7,scale=0.0,scale2=1.0),scene(1,0,half=12,scale=-0.5,scale2=0.0625,live=False,hud=False,hud2=None)]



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
