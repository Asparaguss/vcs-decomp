"""Offline stock-routine replay. Explicit guest memory, no implicit OS services.
FP32 models ordinary finite values. VFPU approximations are not cycle accurate.
"""
from pathlib import Path
import math,struct,hashlib,json,functools
M=0xffffffff
class Stop(Exception):pass
def I(x):return (x^0x80000000)-0x80000000
def checked(x):
    if not -(1<<31)<=x<(1<<31):raise Stop('overflow')
    return x
def reverse(x):return int(f'{x:032b}'[::-1],2)
def ror(x,n):return (x>>(n&31))|(x<<(32-(n&31)))
def fl(x):return struct.unpack('<f',struct.pack('<I',x&M))[0]
def bits(x):
    try:return struct.unpack('<I',struct.pack('<f',x))[0]
    except OverflowError:return bits(math.copysign(math.inf,x))
def fp(x):return fl(bits(x))
def divide(a,b):
    if b:return a/b
    if not a or math.isnan(a):return math.nan
    return math.copysign(math.inf,a*math.copysign(1,b))
def toint(x,op):
    if math.isnan(x) or x>=2147483647:return 0x7fffffff
    if x<=-2147483648:return 0x80000000
    return op(x)&M
def reg(token,i=0,j=0):
    # Matrix, column, row. A row vector strides across columns.
    kind,m,c,r=token
    if kind in 'RE':i,j=j,i
    return int(m)*16+((int(c)+j)&3)*4+((int(r)+i)&3)
def prefix(values,p):
    if not p:return values
    v=values+[0.]*(4-len(values))
    def component(item):
        t=item.strip('-|')
        x=v['XYZW'.index(t)] if t in 'XYZW' else float(t)
        if '|' in item:x=abs(x)
        return -x if item.startswith('-') else x
    return [component(t) for t in p[:len(values)]]
def dot(a,b):return fp(sum(x*y for x,y in zip(a,b)))
def compare(op,x,y):
    if op=='UN':return math.isnan(x) or math.isnan(y)
    return {'GT':x>y,'GE':x>=y,'LT':x<y,'LE':x<=y,'EQ':x==y,'NE':x!=y}[op]
class Program:
    def __init__(self):
        folder=Path(__file__).resolve().parents[4]/'outputs/VCS-Research/whole-engine-r1/lifted'
        data=(folder/'blocks.py').read_bytes()
        if hashlib.sha256(data).hexdigest()!=json.loads((folder/'coverage.json').read_text())['source_sha256']:
            raise Stop('regenerate blocks from the stock analysis')
        self.source=data
        self.index={int(k,16):v for k,v in json.loads((folder/'offsets.json').read_text()).items()}
    @functools.lru_cache(maxsize=8192)
    def get(self,pc):
        if pc not in self.index:raise Stop(f'no block at {pc:08x}')
        start,n=self.index[pc]
        env=dict(__builtins__={},M=M,I=I,checked=checked,bool=bool,reverse=reverse,ror=ror,
                 max=max,min=min,reg=reg,Stop=Stop)
        exec(compile(self.source[start:start+n],f'stock_{pc:08x}','exec'),env)
        return env[f'b_{pc:08x}']
class Machine:
    def __init__(self,program,base=0x08000000,size=0x20000,*,scalar_reference=False):
        # Optional comparator for the scalar C++ operation order. No claim
        # that either arithmetic profile is a bit-exact Allegrex VFPU.
        self.scalar_reference=scalar_reference
        self.program=program;self.base=base;self.mem=bytearray(size)
        self.r=[0]*32;self.f=[0]*32;self.v=[0]*128
        self.r[29]=base+size-256
        self.fcsr=self.cc=self.hi=self.lo=self.barriers=0
        self.ps=self.pt=None;self.hooks={};self.visited=set();self.external=set();self.imports={}
    @property
    def cond(self):return bool(self.fcsr&0x800000)
    def run(self,pc,*args,budget=10000,resume=False):
        if len(args)>8:raise Stop('too many register arguments')
        self.r[4:4+len(args)]=[a&M for a in args]
        if not resume:self.r[31]=0xfffffff0
        for _ in range(budget):
            if pc==0xfffffff0:return self.r[2]
            self.pc=pc
            if pc in self.hooks:
                self.external.add(pc)
                self.hooks[pc](self);pc=self.r[31]
            elif pc in self.imports:
                raise Stop('PSP import '+self.imports[pc])
            else:
                self.visited.add(pc)
                pc=self.program.get(pc)(self)
            self.r[0]=0
        raise Stop(f'block budget reached at {pc:08x}')
    def offset(self,p,n):
        if hasattr(self,'edram') and 0x04000000<=p<=0x04200000-n and not p%n:
            return self.edram+p-0x04000000
        if hasattr(self,'edram') and p+n>self.base+self.edram:raise Stop('outside user memory')
        if p<self.base or p+n>self.base+len(self.mem) or p%n:raise Stop(f'bad guest access {p:08x}, size {n}')
        return p-self.base
    def load(self,p,n=4,signed=False):
        i=self.offset(p,n)
        return int.from_bytes(self.mem[i:i+n],'little',signed=signed)&M
    def store(self,p,x,n=4):
        i=self.offset(p,n);self.mem[i:i+n]=(x&((1<<(8*n))-1)).to_bytes(n,'little')
    def merge(self,p,value,left,write):
        word=self.load(p&~3);shift=8*((3-(p&3)) if left else (p&3))
        if write:
            mask=(M>>shift) if left else (M<<shift)&M
            self.store(p&~3,(word&~mask)|((value>>shift) if left else value<<shift))
        elif left:return (word<<shift)|(value&((1<<shift)-1))
        else:return (word>>shift)|(value&~(M>>shift))
    def hilo(self,fn,a,b):
        if fn in (24,26):a,b=I(a),I(b)
        if fn<26:
            self.lo=a*b&M;self.hi=(a*b>>32)&M
        else:
            q=(abs(a)//abs(b))*(-1 if (a<0)!=(b<0) else 1) if b else (1 if a<0 else -1)
            self.lo=q&M;self.hi=(a-q*b)&M
    def scalar(self,op,d,s,t):
        x,y=fl(self.f[s]),fl(self.f[t])
        if op.startswith('c.'):
            cond=compare(op.split('.')[1].upper(),x,y)
            self.fcsr=(self.fcsr&~0x800000)|(int(cond)<<23);return
        if op in ('trunc.w.s','floor.w.s','ceil.w.s'):
            self.f[d]=toint(x,{'trunc.w.s':math.trunc,'ceil.w.s':math.ceil,'floor.w.s':math.floor}[op]);return
        if op=='mov.s':self.f[d]=self.f[s];return
        self.f[d]=bits({'add.s':lambda:x+y,'sub.s':lambda:x-y,'mul.s':lambda:x*y,
            'div.s':lambda:divide(x,y),'neg.s':lambda:-x,'abs.s':lambda:abs(x),
            'sqrt.s':lambda:math.sqrt(x) if x>=0 else math.nan,'cvt.s.w':lambda:I(self.f[s])}[op]())
    def vector_memory(self,d,p,n,write):
        self.offset(p,n*4)
        for i in range(n):
            if write:self.store(p+i*4,self.v[reg(d,i)])
            else:self.v[reg(d,i)]=self.load(p+i*4)
    def vector(self,op,operands):
        if op=='vflush':return
        if op in ('vpfxs','vpfxt'):
            setattr(self,'ps' if op=='vpfxs' else 'pt',operands.strip('[]').split(','));return
        a=operands.split(',');d=a[0];kind,width=op.split('.');n='sptq'.index(width)+1
        def read(x,k=n):return [fl(self.v[reg(x,i)]) for i in range(k)]
        def write(seq):
            for i,val in enumerate(seq):self.v[reg(d,i)]=bits(val)
        def matrix(x):return [[fl(self.v[reg(x,i,j)]) for i in range(n)] for j in range(n)]
        ps,pt=self.ps,self.pt;self.ps=self.pt=None
        if kind in ('vzero','vone','vidt'):
            # The fixed lane is the row index in R603 and column index in C630.
            lane=int(d[3] if d.startswith('R') else d[2])%n
            write([float(kind=='vone' or (kind=='vidt' and i==lane)) for i in range(n)]);return
        if kind=='vcst':
            write([{'PI':math.pi,'1/PI':1/math.pi,'2/PI':2/math.pi,'PI/2':math.pi/2,'2*PI':2*math.pi}[a[1]]]);return
        if kind=='vfim':write([struct.unpack('<e',struct.pack('<H',int(a[1],16)))[0]]);return
        if kind=='vs2i' or kind=='vh2f':
            src=[self.v[reg(a[1],i)] for i in range(n)]
            for j in range(2*n):
                h=(src[j//2]>>(16*(j%2)))&65535
                self.v[reg(d,j)]=h<<16 if kind=='vs2i' else bits(struct.unpack('<e',struct.pack('<H',h))[0])
            return
        if kind=='vi2f':
            write([I(self.v[reg(a[1],i)])*2.**-int(a[2],16) for i in range(n)]);return
        if kind=='vf2h':
            self.v[reg(d)]=int.from_bytes(struct.pack('<ee',*read(a[1],2)),'little');return
        if kind in ('vmmul','vmmov','vmidt','vmscl','vtfm3','vtfm4','vhtfm4'):
            src=matrix(a[1]) if kind!='vmidt' else None
            if kind.startswith(('vtfm','vhtfm')):
                v=read(a[2])
                if kind=='vhtfm4':v[-1]=1.
                write([dot(row,v) for row in src]);return
            b=matrix(a[2]) if kind=='vmmul' else None
            scale=read(a[2],1)[0] if kind=='vmscl' else 1.
            for j in range(n):
                for i in range(n):
                    value=float(i==j) if kind=='vmidt' else (dot(src[i],b[j]) if b else src[j][i]*scale)
                    self.v[reg(d,i,j)]=bits(value)
            return
        x=prefix(read(a[1]),ps)
        if kind=='vf2iz':
            for i,val in enumerate(x):self.v[reg(d,i)]=toint(val*2**int(a[2],16),math.trunc)
            return
        if kind=='vrot':
            angle=x[0]*math.pi/2
            write([{'C':math.cos(angle),'S':math.sin(angle),'0':0.}[q.strip('[]')] for q in a[2:]]);return
        if kind in ('vcmovt','vcmovf'):
            if bool(self.cc&(1<<int(a[2][3])))==(kind=='vcmovt'):write(x)
            return
        if kind=='vavg':write([sum(x)/n]);return
        unary={'vabs':abs,'vneg':lambda v:-v,'vmov':lambda v:v,'vocp':lambda v:1-v,
               'vsat1':lambda v:max(0,min(1,v)),'vrcp':lambda v:divide(1,v),
               'vrsq':lambda v:divide(1,fp(math.sqrt(v)) if self.scalar_reference else math.sqrt(v)) if v>=0 else math.nan,
               'vsqrt':lambda v:math.sqrt(v) if v>=0 else math.nan,'vlog2':math.log2,
               'vexp2':lambda v:2**v,'vcos':lambda v:math.cos(math.pi*v/2),
               'vsin':lambda v:math.sin(math.pi*v/2),'vasin':lambda v:math.asin(v)*2/math.pi}
        if kind in unary:write([unary[kind](z) for z in x]);return
        y=prefix(read(a[2]),pt)
        if kind=='vcmp':
            flags=[compare(d,s,t) for s,t in zip(x,y)]
            self.cc=(self.cc&~(48|(1<<n)-1))|sum(int(v)<<i for i,v in enumerate(flags))|(any(flags)<<4)|(all(flags)<<5)
        elif kind=='vcrsp':write([fp(x[i]*y[j])-fp(x[j]*y[i]) for i,j in [(1,2),(2,0),(0,1)]])
        elif kind=='vscl':write([z*y[0] for z in x])
        elif kind in ('vdot','vhdp'):
            if kind=='vhdp':x[-1]=1
            if self.scalar_reference:
                write([functools.reduce(lambda a,b:fp(a+b),(fp(i*j) for i,j in zip(x,y)))])
            else:write([dot(x,y)])
        else:
            fn={'vmin':min,'vmax':max,'vsub':lambda s,t:s-t,'vadd':lambda s,t:s+t,
                'vmul':lambda s,t:s*t,'vdiv':divide,'vslt':lambda s,t:float(s<t)}[kind]
            write([fn(s,t) for s,t in zip(x,y)])
