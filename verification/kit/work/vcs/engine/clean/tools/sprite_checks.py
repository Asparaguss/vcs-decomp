"""Lifted checks of six sprite vertex emitters and the five surrounding draw paths."""
from offline_checks import *

BOX=0x08c90000
TINTS=BOX+0x100
OUTSIDE=BOX+0x200
SCREEN=BOX+0x400
UV=BOX+0x600
PAD=bytes((17+i*29)&255 for i in range(160))

def scale(x,s):return fp(fp(x)*fp(s))
def texel(x):return int(fp(scale(x,32768.)+.5))&65535

def vertex(xy,uv,color,z,prior):
    out=bytearray(prior)
    if uv is not None:struct.pack_into('<HH',out,0,*map(texel,uv))
    out[4:8]=color
    struct.pack_into('<hhH',out,8,int(xy[0]),int(xy[1]),int(fp(z))&65535)
    return bytes(out)

def replay(n):
    m,engine,s,t=start(n)
    v=s['radarVertexBuffer']
    calls=[]
    tests=Counter()
    transcript=bytearray()
    def state(vm):calls.append(tuple(vm.r[4:6]))
    def emit(vm):
        assert tuple(vm.r[4:7])==(5,v,4)
        calls.append('emit')
        assert vm.get(v-16,len(PAD))==expected
        vm.r[2]=1
    m.hooks[s['drawRadarPrimitive']]=emit
    m.hooks[s['setRadarState']]=state
    colors=[TINTS+i*4 for i in range(4)]
    def launch(name,dst,rows,args,floats=(),commands=()):
        nonlocal expected
        m.put(v-16,PAD)
        m.put(OUTSIDE-16,PAD)
        expected=bytearray(PAD)
        for i,row in enumerate(rows):
            j=16+16*i
            expected[j:j+16]=vertex(*row,PAD[j:j+16])
        snapshot=m.get(BOX,0x120)
        calls.clear()
        if floats:m.f[12:20]=[bits(x) for pair in floats for x in pair]
        m.run(s[name],*args)
        assert calls==list(commands),(name,calls,commands)
        assert m.get(BOX,len(snapshot))==snapshot
        got=m.get(dst-16,len(PAD))
        assert got==expected,(name,[(j,a,b) for j,(a,b) in enumerate(zip(got,expected)) if a!=b][:16])
        assert m.get((v if dst==OUTSIDE else OUTSIDE)-16,len(PAD))==PAD
        tests[name]+=1
        transcript.extend(got)
    expected=None
    order=(2,3,1,0)
    # Coordinates are deliberately asymmetric, also after truncating and scaling.
    x0,y0,x1,y1=map(fp,(-8.99,23.7,117.49,-70.2))
    m.put(BOX,struct.pack('<4f',x0,y0,x1,y1))
    quad=[(-9.25,8.75),(78.5,-4.75),(6.25,42.9),(125.1,-21.5)]
    default=[(0.,0.),(1.,0.),(1.,1.),(0.,1.)]
    uv=[(-.25,1./65536),(.125,.99),(1.,0.),(.67,1.3)]
    mapped=[uv[i] for i in (0,1,3,2)]
    def scaled(points,enabled=True):
        return [(scale(x,sx),scale(y,sy)) if enabled else (fp(x),fp(y)) for x,y in points]
    for (sx,sy),z,alpha in product([(1.,1.),(.75,1.25),(1.2,.33),(-1.,0.)],
                                  (0.,.75,1.,27.9,65535.),range(16)):
        for name,value in [('screenScaleX',sx),('screenScaleY',sy),('spriteDepth',z)]:m.store(s[name],bits(value))
        rgba=[bytes((20+i,45+7*i,0x80-i,255 if alpha>>i&1 else 17*i)) for i in range(4)]
        m.put(TINTS,b''.join(rgba))
        def make(points,tex=default,mono=False):
            return [(points[j],tex[i],rgba[0 if mono else j],z) for i,j in enumerate(order)]
        def shape(shade,blend):
            return [(1,0),(5,shade),(4,0),(6,0),(10,int(blend)),'emit',(4,1),(6,1),(5,2)]
        box=[(x0,y0),(x1,y0),(x0,y1),(x1,y1)]
        for flag in (0,1,255):
            points=scaled(box,flag)
            launch('setBoxVertices',v,make(points),[BOX,*colors,flag])
            launch('drawBox',v,make(points,mono=True),[BOX,TINTS,flag],(),shape(1,rgba[0][3]!=255))
        launch('emitBox',v,make(scaled(box),mono=True),[BOX,TINTS],(),['emit'])
        launch('drawColorBox',v,make(scaled(box)),[BOX,*colors],(),
               [(1,0),(4,0),(6,0),(10,0),'emit',(4,1),(6,1)])
        launch('setQuadVertices',v,make(scaled(quad,False)),colors,quad)
        launch('drawScaledQuad',v,make(scaled(quad),mono=True),[TINTS],quad,shape(1,rgba[0][3]!=255))
        launch('drawColorQuad',v,make(scaled(quad,False)),colors,quad,shape(2,alpha!=15))
        launch('setUvVertices',v,make(scaled(box),mapped),[BOX,*colors],uv)
        launch('fillUvVertices',OUTSIDE,make(scaled(box),mapped),[OUTSIDE,BOX,*colors],uv)
        if alpha not in (0,15):continue
        for p,a in [(SCREEN,quad*2),(UV,uv*2)]:
            m.put(p,struct.pack('<16f',*(x for pair in a for x in pair)))
        before=m.get(SCREEN,0x240)
        for count in (-2,0,1,2,4,7,8):
            rows=[(xy,tex,rgba[0],fp(fp(z)-1.)) for xy,tex in zip(scaled(quad*2,False),uv*2)]
            launch('radarVertices',v,rows[:max(count,0)],[count,SCREEN,UV,TINTS])
            rows=[(xy,None,b'\xff'*4,z) for xy in scaled(quad*2,False)]
            launch('setWhiteVertices',v,rows[:max(count,0)],[count,SCREEN])
            assert m.get(SCREEN,len(before))==before
    assert len(tests)==11
    return dict(revision=n,tests=tests,total=sum(tests.values()),sha256=sha(transcript),lifted_sha256=sha(engine.source),
                **coverage(m,s,t,tests,('setRadarState','drawRadarPrimitive')),
                scope='Offline lifted US instructions. Synthetic XY, UV, tint and depth. Draw and state calls intercepted. No graphics submission or pixels.')
if __name__=='__main__':run('sprite-vertices',replay)
