"""US lighting. RGB arithmetic rounds at the original single-precision boundaries.
The fourth lane is copied from each destination record's source, never scaled.
"""
from cpu_cases import *
from dataclasses import dataclass
from random import Random

BODIES=('packAmbient','restoreLighting','disableDirectional','enableDirectional',
        'setDefaultAmbient','restoreAmbient','applyModelAmbient','uniformLighting',
        'scaleLighting','brightenLighting')
SHIFTED=True
LOCATIONS=dict(ambientLight=0x08babd2c,directionalLight=0x08babd30,
   worldAmbient=0x08bb3e70,modelAmbient=0x08bb3e80,worldDirectional=0x08bb3e90,
   scaledAmbient=0x08bb3ea0,scaledDirectional=0x08bb3eb0,
   defaultAmbient=0x08babd44,ambientScale=0x08babd54,packedAmbient=0x08bb3ec0)

@dataclass(frozen=True)
class Probe(Case):
    fargs:tuple=()

def fixtures(shift=0):
    rng=Random(0x088b73ec)
    p={k:a+shift for k,a in LOCATIONS.items()}
    region=0x08babd20+shift
    red,model,sky=(p[k] for k in ('worldAmbient','modelAmbient','worldDirectional'))
    white,lit,sun=(p[k] for k in ('defaultAmbient','scaledAmbient','scaledDirectional'))
    values=(0.,-0.,.0625,.25,.5,1.,fp(.1),fp(.3),fp(.9),fp(1/255),fl(0x3f7fffff),1.25)
    for i in range(len(values)):
        for fn in BODIES:
            # Distinct assignment sources and guards for every call.
            raw=bytearray(rng.randbytes(0x8220))
            a=region+128
            b=a if i==10 else region+208
            if fn=='uniformLighting':
                if i%4==0 or i%4==2:a=0
                if i%4==0 or i%4==1:b=0
            scale=(.5,1.,.75,1.25)[i%4]
            struct.pack_into('<II',raw,p['ambientLight']-region,a,b)
            struct.pack_into('<f',raw,p['ambientScale']-region,scale)
            colours={}
            for j,ptr in enumerate((red,model,sky,lit,sun,white)):
                rgb=[values[(i+2*k+j)%len(values)] for k in range(3)]
                alpha=(0x80000000,0x3f7fffff,0x3f800000,0x3e000001,0x40000000,0)[j]
                colours[ptr]=rgb+[fl(alpha)]
                struct.pack_into('<4f',raw,ptr-region,*colours[ptr])
            before=bytes(raw)
            writes=[]
            def store(addr,v,size=4):
                assert 0<=addr-region<=len(raw)-size
                raw[addr-region:addr-region+size]=v.to_bytes(size,'little')
                writes.append((addr,v,size))
            def assign(to,source):
                for k,v in enumerate(colours[source]):store(to+24+4*k,bits(v))
            def pack():
                # No per-channel saturation. Adjacent bytes can receive a carry.
                rgb=[int(fp(fp(x*255)*scale)) for x in colours[red][:3]]
                store(p['packedAmbient'],sum(x<<(8*k) for k,x in enumerate(rgb))&0xffffffff)
            def channels(target,rgb,descending=False):
                colours[target][:3]=rgb
                for k in ((2,1,0) if descending else (0,1,2)):store(target+4*k,bits(rgb[k]))
            args=fargs=()
            if fn=='packAmbient':
                args=(red,)
                pack()
            elif fn=='uniformLighting':
                x=values[i]
                fargs=(bits(x),)
                for obj in (model,red,sky):channels(obj,[x]*3,True)
                pack()
                if a:assign(a,red)
                if b:assign(b,sky)
            elif fn=='scaleLighting':
                x=values[i]
                fargs=(bits(x),)
                channels(lit,[fp(x*v) for v in colours[red][:3]])
                channels(sun,[fp(x*v) for v in colours[sky][:3]])
                assign(a,lit)
                assign(b,sun)
            elif fn=='brightenLighting':
                channels(lit,[fp(.6)]*3)
                channels(sun,[fp(v+fp(fp(1-v)*fp(.4))) for v in colours[sky][:3]])
                assign(a,lit)
                assign(b,sun)
            elif fn in ('restoreAmbient','restoreLighting'):
                assign(a,red)
                pack()
                if fn=='restoreLighting':assign(b,sky)
            elif fn in ('enableDirectional','disableDirectional'):
                store(b+2,int(fn=='enableDirectional'),1)
            elif fn=='setDefaultAmbient':assign(a,white)
            elif fn=='applyModelAmbient':assign(a,model)
            else:raise AssertionError(fn)
            group='shared-source' if a and a==b else 'missing-light' if not a or not b else 'independent'
            yield Probe(fn,region,args,before,bytes(raw),tuple(writes),group,None,fargs)

def exercise(m,s):
    assert all(s[k]==v for k,v in LOCATIONS.items())
    seen=[];store=m.store;sp=m.r[29];gp=m.r[28]
    def capture(p,x,n=4):
        if not sp-8192<=p<sp+128:seen.append((p,x&((1<<(8*n))-1),n))
        store(p,x,n)
    m.store=capture
    counts=Counter();calls=Counter();details=[]
    for j,c in enumerate(fixtures()):
        seen.clear()
        m.put(c.address,c.before)
        m.f[12:16]=list(c.fargs)+[0]*(4-len(c.fargs))
        value=m.run(s[c.name],*c.args)
        where=(j,c.name,c.args,c.group,c.fargs)
        assert c.result is None or value==c.result,(where,hex(value),hex(c.result))
        assert tuple(seen)==c.writes,(where,seen[:10],c.writes[:10])
        assert m.get(c.address,len(c.before))==c.after and gp==m.r[28] and sp==m.r[29],where
        details.append((c.name,c.args,c.fargs,sha(c.before),sha(c.after),c.result,c.writes))
        counts[c.group]+=1;calls[c.name]+=1
    return dict(cases=digest(details),calls=dict(calls),tests=dict(counts))

def replay(n):
    m,engine,s,targets=start(n)
    result=exercise(m,s)
    cov=coverage(m,s,targets,BODIES)
    assert len(cov['matched'])==len(BODIES)
    return dict(**cov,**result,script=filehash(Path(__file__)),
        scope='All non-stack stores ordered. Bounded finite colour inputs, null and shared lights. No pixel or hardware claims.')
if __name__=='__main__':run('lighting',replay)
