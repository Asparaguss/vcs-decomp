"""Projection command words, camera state and scope bookkeeping at two module bases."""
from cpu_cases import *
from dataclasses import dataclass
from random import Random

BODIES=('endProjection','attachCameraFrame','setNearClip','setFarClip','setFogDistance',
        'setViewWindow','readSecond','writeProjectionMatrix','callViewList','linkArrayScope','sceneLine')
SHIFTED=True
LOCATIONS={'D_08bab988':0x08bab988,'viewListDirty':0x08bb3e40,'geDisplay':0x08bc7370,
           'viewCommands':0x08c60680,'arrayScope':0x08ba47ec}

@dataclass(frozen=True)
class Probe(Case):
    fargs:tuple=()

def fixtures(shift=0):
    rng=Random(0x8890994)
    def row(fn,raw,args,changes,label,ret=None,region=AREA,fargs=()):
        before=bytes(raw)
        after=bytearray(before)
        writes=[]
        for p,v,*width in changes:
            count=width[0] if width else 4
            assert 0<=p-region<=len(after)-count
            after[p-region:p-region+count]=v.to_bytes(count,'little')
            writes.append((p,v,count))
        return Probe(fn,region,args,before,bytes(after),tuple(writes),label,ret,fargs)
    def region(key):return LOCATIONS[key]+shift
    for i in range(72):
        raw=bytearray(rng.randbytes(320))
        matrix=AREA+16
        cursor=AREA+112
        start=AREA+160+4*(i%9)
        values=[rng.getrandbits(32) for j in range(16)]
        # The GE takes the upper 24 bits. No arithmetic or rounding takes place.
        values[i%16]=[0x80000000,0x7f800000,0xff800000,0x7fc03301,0x7fffff,
                      0x00800000,0x3f8000ff,0x3f800100,0x80800000][i%9]
        struct.pack_into('<16I',raw,matrix-AREA,*values)
        struct.pack_into('<4I',raw,cursor-AREA,start,start,start+68,start+80)
        commands=[62<<24]+[(63<<24)|(v>>8) for v in values]
        pairs=[]
        for j,w in enumerate(commands):
            pairs.extend([(start+4*j,w),(cursor,start+4*(j+1))])
        yield row('writeProjectionMatrix',raw,(cursor,matrix),pairs,'projection-24')
    for dirty in (0,1,2,255):
        flag=region('viewListDirty')
        display=region('geDisplay')
        address=region('viewCommands')
        base=flag-16
        raw=bytearray(display+160-base)
        out=display+48
        raw[flag-base]=dirty
        struct.pack_into('<6I',raw,display-base,out,out,out+64,out+88,0xababab,0xff)
        upper=(address>>8)&0xf0000
        changes=[(display+20,upper),(out,0x10000000|upper),(display,out+4),
                 (out+4,0x0a000000|(address&0xffffff)),(display,out+8),
                 (display+20,255),(flag,0,1)] if dirty else []
        yield row('callViewList',raw,(),changes,'dirty' if dirty else 'clean',region=base)
    samples=[0.,-0.,.25,-2.,1.,1.5,2.,-3.,128.,0.03125]
    for i,(x,y) in enumerate(product(samples,repeat=2)):
        cam=AREA+16
        win=AREA+188
        raw=bytearray(rng.randbytes(256))
        struct.pack_into('<I',raw,cam+4-AREA,0)
        struct.pack_into('<2f',raw,win-AREA,x,y)
        writes=[(cam+96,bits(x)),(cam+100,bits(y))]
        if not x:writes.append((cam+96,bits(1.0)))
        if not y:writes.append((cam+100,bits(1.0)))
        writes.extend([(cam+108,bits(1/(y or 1.0))),(cam+104,bits(1/(x or 1.0)))])
        yield row('setViewWindow',raw,(cam,win),writes,'window',cam)
        if i%4:continue
        other=0 if i%8 else AREA+184
        yield row('attachCameraFrame',raw,(cam,other),[(cam+4,other)],'frame',cam)
        for k,fn in enumerate(('setNearClip','setFarClip','setFogDistance')):
            d=bits(samples[(i//4+k)%len(samples)])
            yield row(fn,raw,(cam,),[(cam+120+4*k,d)],'float-argument',cam,fargs=(d,))
        p=region('D_08bab988')
        yield row('endProjection',rng.randbytes(48),(cam,),[(p,0)],'end',cam,p-16)
    for i in range(48):
        top=region('arrayScope')
        base=top-16
        raw=bytearray(rng.randbytes(256))
        prev=base+192 if i%2 else 0
        scope=base+32;progress=base+144
        struct.pack_into('<I',raw,16,prev)
        mode=i%4
        stores=[(scope,prev),(top,scope),(scope+4,4,1),(scope+8,progress)]
        stores.extend((progress+4*j,mode if j==4 else 0) for j in range(9))
        yield row('linkArrayScope',raw,(scope,progress,mode),stores,'array-guard',region=base)
    for pre,value,end in product((b'',b'\n',b'\r',b'\r\n\n\r'),(b'',b'act',b'// clip',b'A'*31,b'\xe9'),
                                 (b'',b'\nmore',b'\rmore',b'\r\nmore')):
        raw=bytearray(rng.randbytes(192))
        p=AREA+16;dest=AREA+96
        input_=pre+value+end+b'\0'
        raw[16:16+len(input_)]=input_
        line=input_.rstrip(b'\0').lstrip(b'\r\n')
        text=line.split(b'\r')[0].split(b'\n')[0]
        if text:
            writes=[(dest+i,v,1) for i,v in enumerate(text+b'\0')]
            result=p+len(input_)-1-len(line)+len(text)
        else:writes=[];result=0
        yield row('sceneLine',raw,(p,dest,64),writes,'scene-line',result)

def replay(n):
    m,engine,s,targets=start(n)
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
    cov=coverage(m,s,targets,BODIES)
    assert len(cov['matched'])==len(BODIES)
    return dict(**cov,cases=digest(details),calls=dict(calls),tests=dict(counts),script=filehash(Path(__file__)),
        scope='No frame installed on window or clip setters. GE command data only. Synthetic scene line and guard memory.')
if __name__=='__main__':run('projection',replay)
