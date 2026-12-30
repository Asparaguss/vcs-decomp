"""Linked scene references, frame indices and per-list display memory ownership."""
from cpu_cases import *
from random import Random
BODIES=('registerReference','restoreReference','resolveReferences','pruneReferences',
        'holdDisplayMemory','resetListBuffers','readDeferred','clearModelTexture','frameIndex',
        'sameCoordinates','differentCoordinates','sceneClock')
SHIFTED=True
FREE=0x08bb44cc
DISPLAY=0x08bafac0
INDEX=0x08bafad0
LISTS=0x08bafb04
VIDEO=0x08bafb28

def fixtures(shift=0):
    rng=Random(0x8a073d8)
    def create(start=AREA):
        nonlocal base,raw,changes
        base=start
        raw=bytearray(rng.randbytes(400))
        changes=[]
    def put(p,*xs):struct.pack_into('<'+'I'*len(xs),raw,p-base,*xs)
    def row(fn,args,kind,answer=None):
        final=bytearray(raw)
        for k,v,w in changes:
            assert 0<=k-base<=len(final)-w
            final[k-base:k-base+w]=v.to_bytes(w,'little')
        return Case(fn,base,tuple(k&0xffffffff for k in args),bytes(raw),bytes(final),tuple(changes),kind,answer)
    def set_(p,v,width=4):changes.append((p,v&((1<<(8*width))-1),width))
    base=raw=changes=None
    for cnt in (0,1,2,4,6):
        for kind in (0,1,2,6):
            for mask in sorted({0,1,2,(1<<cnt)-1,0x2a}):
                free=FREE+shift
                create(free-12)
                entity=base+32
                nodes=[base+128+j*8 for j in range(cnt)]
                refs=[base+256+j*4 for j in range(cnt+1)]
                available=base+224 if mask&1 else 0
                next_free=base+232
                put(free,available)
                if available:put(available,next_free,0)
                put(next_free,0,0)
                first=nodes[0] if cnt else 0
                put(entity+68,first,0x84200001|(kind<<1))
                for i,node in enumerate(nodes):
                    put(node,nodes[i+1] if i+1<cnt else 0,refs[i])
                    put(refs[i],entity if mask>>i&1 else entity+8)
                for target in sorted({refs[0],refs[cnt//2],refs[-1]}):
                    changes=[]
                    if kind!=1 and target==refs[-1] and available:
                        set_(free,next_free)
                        set_(available,first)
                        set_(entity+68,available)
                        set_(available+4,target)
                    yield row('registerReference',(entity,target),'register')
                    changes=[]
                    if target!=refs[-1]:
                        i=refs.index(target)
                        set_(nodes[i-1] if i else entity+68,nodes[i+1] if i+1<cnt else 0)
                        set_(nodes[i],available)
                        set_(free,nodes[i])
                    yield row('restoreReference',(entity,target),'unlink')
                changes=[]
                if kind!=6 and cnt:
                    for j in range(cnt):
                        if mask>>j&1:set_(refs[j],0)
                    set_(nodes[-1],available)
                    set_(free,first)
                    set_(entity+68,0)
                yield row('resolveReferences',(entity,),'resolve')
                changes=[]
                prev=entity+68
                for j,node in enumerate(nodes):
                    if mask>>j&1:prev=node
                    else:
                        set_(prev,nodes[j+1] if j+1<cnt else 0)
                        set_(node,available)
                        set_(free,node)
                        available=node
                yield row('pruneReferences',(entity,),'prune')
    for idx,used,count,first in product((0,1),(0,1,2,3),(1,2,32767),(0xffffffff,0x08c06010)):
        create(DISPLAY+shift-16)
        p=base+128
        hold=DISPLAY+shift+idx*4
        put(DISPLAY+shift,first,first)
        put(INDEX+shift,idx)
        put(p,count,0xffffffff if used&1 else 0,0xffffffff if used&2 else 0,0xf00d51de)
        if not (used>>idx&1):
            set_(p,count+1)
            set_(p+4+idx*4,first)
            set_(hold,p)
        yield row('holdDisplayMemory',(p+16,),'one-hold-per-list')
    for x in (0,1,2,0xfffffffe,0xffffffff):
        create(INDEX+shift-8)
        put(INDEX+shift,x)
        yield row('readDeferred',(),'queue-open',int(x!=0xffffffff))
    for k in (0,0x4000000,0x4044000,0x40a0000):
        create(LISTS+shift-8)
        put(VIDEO+shift,k)
        set_(LISTS+shift,k)
        set_(LISTS+shift+4,k+0x44000)
        yield row('resetListBuffers',(),'frame-offset')
    for key in (0,1,65535,0x8000,32767):
        create()
        data=base+64
        struct.pack_into('<H',raw,64+30,key)
        set_(data+30,65535,2)
        yield row('clearModelTexture',(data,),'texture-reset')
    for length in (0,1,2,3,7,17):
        for query in (-1,0,6,7,127,128,255,256):
            create()
            tree=base+16
            table=base+128
            put(tree+4,length)
            put(tree+48,table)
            ids=([0,255,6,127,7,128,6]*3)[:length]
            for i,k in enumerate(ids):raw[table-base+8*i]=k
            yield row('frameIndex',(tree,query),'frame-lookup',ids.index(query) if query in ids else 0)
    for k in range(40):
        create()
        a,b=base+48,base+64
        values=[bits(float(k*16)),bits(-1.25),bits(1.0),rng.getrandbits(32)]
        other=values[:]
        other[k%4]^=8
        if k%5==0:values[0]=0;other[0]=0x80000000
        put(a,*values)
        put(b,*other)
        equal=all(fl(x)==fl(y) for x,y in zip(values[:3],other[:3]))
        yield row('sameCoordinates',(a,b),'compare-xyz',int(equal))
        yield row('differentCoordinates',(a,b),'compare-xyz',int(not equal))
    for t in (0.0,0.0009,0.001,0.0015,0.125,0.5,1.234567,9.9999,60,3600,86400):
        create()
        data=base+16
        put(data+32,bits(t))
        yield row('sceneClock',(data,),'milliseconds',int(fp(fp(t)*1000.0)))

def replay(n):
    sym=read(OUT/f'build-{n:04d}/symbols.json')
    for k,v in dict(freeReferences=FREE,displayMemory=DISPLAY,showIndex=INDEX,listBuffers=LISTS,videoBase=VIDEO).items():
        assert int(sym[k],16)==v
    return check_cases(n,fixtures(),BODIES,[Path(__file__)],
               'Controlled references and display arrays. No display submission or allocator hook. Two valid display banks only.')
if __name__=='__main__':run('ownership',replay)
