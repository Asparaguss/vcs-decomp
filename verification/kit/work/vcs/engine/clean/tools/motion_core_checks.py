"""Non-allocating clump, clip and frame slot tests with separate integer and float arguments."""
from cpu_cases import *
from dataclasses import dataclass
from random import Random
import jump_tables

BODIES=('jointLabel','jointForSlot','findRiderAnimation','initClumpTracks','resetMotionTrack',
        'setMotionRates','setMotionSpeed','setMotionSpeedExcept','onAnimationEnd','onAnimationDelete')
SHIFTED=True
SIGNS=(0x00000000,0x80000000,0xbf800000,0x3f800000,0x3f333333,0x44040000,0xc0ad0000,0x00800000)
LABELS={0:0x08bb130c,1:0x08bb1304,2:0x08bb12fc,3:0x08bb12f4,4:0x08bb12ec,5:0x08bb12e4,
    6:0x08bb12e0,21:0x08b827d0,22:0x08bb1314,23:0x08bb1320,24:0x08bb132c,25:0x08bb1334,
    31:0x08b827e4,32:0x08bb1340,33:0x08bb134c,34:0x08bb1358,35:0x08bb1360,
    41:0x08bb136c,42:0x08bb1374,43:0x08bb137c,51:0x08bb1384,52:0x08bb138c,53:0x08bb1394}
SLOTS=[-1,3,5,32,22,34,24,41,51,43,53,52,42,33,23,31,21,4]

@dataclass(frozen=True)
class MotionCase(Case):
    fargs:tuple=()

def fixtures(shift=0):
    rng=Random(0x8856438)
    def row(fn,args,pairs,kind,result=None,floats=()):
        future=bytearray(data)
        for p,v in pairs:
            assert 0<=p-AREA<=len(data)-4
            struct.pack_into('<I',future,p-AREA,v)
        return MotionCase(fn,AREA,args,bytes(data),bytes(future),tuple((p,v,4) for p,v in pairs),
                          kind,result,floats)
    data=rng.randbytes(64)
    for k in (*range(70),0x80000000,0x7fffffff,0xffffffff):
        tag=LABELS[k]+shift if k in LABELS else 0
        yield row('jointLabel',(k,),[],'label' if tag else 'unknown',tag)
        yield row('jointForSlot',(k,),[],'slot',(SLOTS[k] if k<len(SLOTS) else -1)&0xffffffff)
    for j in range(24):
        data=rng.randbytes(192);clip=AREA+32+4*(j%4)
        yield row('initClumpTracks',(clip,),[(clip+k,0) for k in (8,12,16,0,4)],'list',clip)
        yield row('resetMotionTrack',(clip,),[(clip+k,0 if k>=16 else 0xffffffff) for k in (24,20,28,16,12,8)],'reset')
        f=SIGNS[j%8];g=SIGNS[(j+3)%8]
        yield row('setMotionRates',(clip,),[(clip+16,f),(clip+36,g)],'rates',floats=(f,g))
        for kind,name in [(1,'onAnimationEnd'),(2,'onAnimationDelete')]:
            callback=0 if j%2 else AREA+120
            owner=AREA+144 if j%3 else 0
            yield row(name,(clip,callback,owner),[(clip+52,kind),(clip+56,callback),(clip+60,owner)],'event')
    for count in range(9):
        data=bytearray(rng.randbytes(768))
        clump=AREA+16;head=AREA+64
        items=[AREA+112+k*72 for k in range(count)]
        rng.shuffle(items)
        ids=[-32768,6,-1,6,0,1,32767,13][:count]
        flags=[1,2,16,0x8000,3,0,0x80000000,0xffffffff][:count]
        def store(p,v):struct.pack_into('<I',data,p-AREA,v)
        store(clump+24,head)
        store(head,items[0] if count else 0)
        for k,item in enumerate(items):
            store(item,items[k+1] if k+1<count else 0)
            store(item+4,items[k-1] if k else head)
            store(item+8,flags[k])
            struct.pack_into('<h',data,item-AREA+48,ids[k])
        for wanted in (-32768,-1,0,6,13,32767,65535):
            match=items[ids.index(wanted)] if wanted in ids else 0
            yield row('findRiderAnimation',(clump,wanted&0xffffffff),[],'first-index',match)
        masks=[0,1,2,3,0x8000,0x80000000,0xffffffff]
        for j,mask in enumerate(masks):
            speed=SIGNS[(count+j)%8]
            for exclude in [None,0,1,2,16,0xffffffff]:
                tests=zip(items,flags,strict=True)
                writes=[(p+36,speed) for p,b in tests if (not mask or mask&b) and not (exclude and exclude&b)]
                name='setMotionSpeedExcept' if exclude is not None else 'setMotionSpeed'
                args=(clump,mask,exclude) if exclude is not None else (clump,mask)
                yield row(name,args,writes,'flags',floats=(speed,))

def replay(n):
    _,engine,s,targets=start(n)
    m=Guest(engine,0x08b70000,0x180000)
    m.r[28]=BASE+Reference().gp
    tables=read(OUT/f'build-{n:04d}/tables.json')
    payload={}
    for name,p,length in [('jointLabel',0x08b827f8,216),('jointForSlot',0x08b828d0,68)]:
        t=tables[name]
        buf=jump_tables.image({name:t},BASE)
        assert t['address']==p and len(buf)==length
        m.put(p,buf);payload[p]=buf
    sp=m.r[29];gp=m.r[28]
    seen=[];store=m.store
    def capture(p,x,n=4):
        if not (sp-8192<=p<sp+128):seen.append((p,x&((1<<(8*n))-1),n))
        store(p,x,n)
    m.store=capture
    counts=Counter();calls=Counter();details=[]
    for c in fixtures():
        seen.clear()
        m.put(c.address,c.before)
        m.f[12:16]=list(c.fargs)+[0]*(4-len(c.fargs))
        value=m.run(s[c.name],*c.args)
        where=(c.name,c.args,c.group,c.fargs)
        assert c.result is None or value==c.result,(where,hex(value),hex(c.result))
        assert tuple(seen)==c.writes,(where,seen,c.writes)
        assert m.get(c.address,len(c.before))==c.after and gp==m.r[28] and sp==m.r[29],where
        details.append((c.name,c.args,c.fargs,sha(c.before),sha(c.after),c.result,c.writes))
        counts[c.group]+=1;calls[c.name]+=1
    assert all(m.get(p,len(buf))==buf for p,buf in payload.items())
    cov=coverage(m,s,targets,BODIES)
    assert len(cov['matched'])==len(BODIES)
    return dict(**cov,cases=digest(details),calls=dict(calls),tests=dict(counts),script=filehash(Path(__file__)),
        tables={hx(p):sha(buf) for p,buf in payload.items()},
        scope='Guarded clump links, signed indices, event pointers, float registers and two linked jump tables.')
if __name__=='__main__':run('motion-core',replay)
