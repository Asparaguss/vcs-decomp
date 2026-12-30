"""Paired GE command and member-vector checks, including arguments 9 and 10."""
from cpu_cases import *
from dataclasses import replace
from random import Random
import projection_checks

SHIFTED=True
BODIES=('resetCursor','openCursor','writeDisplayProjection','clearBuffers','drawScaledStrips',
        'setDisplayLight','setDisplayLightColor','groupCount','groupContains')
WIDTH=0x08bafb38

def fixtures(shift=0):
    rng=Random(0x88dfa08)
    for c in projection_checks.fixtures(shift):
        if c.name=='writeProjectionMatrix':
            yield replace(c,name='writeDisplayProjection')
    def init(base=AREA,n=512):
        nonlocal raw,origin,lst,first,top,edits
        raw=bytearray(rng.randbytes(n))
        origin=base
        lst,first,top=base+32,base+96,base+n-16
        edits=[]
        struct.pack_into('<IIII',raw,32,first,first,top,top)
    def row(fn,args,group,ret=None):
        final=bytearray(raw)
        for p,v,n in edits:
            assert 0<=p-origin<=len(raw)-n
            final[p-origin:p-origin+n]=v.to_bytes(n,'little')
        return Case(fn,origin,tuple(a&0xffffffff for a in args),bytes(raw),bytes(final),tuple(edits),group,ret)
    def word(p,v):edits.append((p,v&0xffffffff,4))
    def emit(values):
        for j,v in enumerate(values):
            word(first+j*4,v)
            word(lst,first+(j+1)*4)
    def primitive(addr,n,layout,clear=None):
        upper=addr>>8&0xf0000
        commands=[0x12800000|layout,0x10000000|upper,0x01000000|(addr&0xffffff),0x04060000|n]
        if clear is not None:commands=[0xd3000001|(clear<<8)]+commands+[0xd3000000]
        emit(commands)
        i=2 if clear is not None else 0
        edits.insert(i,(lst+12,addr,4))
        edits.insert(i+3,(lst+20,upper,4))
    raw=origin=lst=first=top=edits=None
    for n in (None,0,1,2,3,4,5,62,64,127,128,255):
        init()
        p=first if n is not None else 0
        for offset in (0,4):word(lst+offset,p)
        for offset in (8,12):word(lst+offset,p+((n or 0)&~3))
        word(lst+20,255)
        if n is None:yield row('resetCursor',(lst,),'cursor-reset',lst)
        else:yield row('openCursor',(lst,p,n),'cursor-alignment',lst)
    for slot in (-2147483648,-2,-1,0,1,2,3,4,5,255,2147483647):
        idx=slot if 1<=slot<=3 else 0
        for typ,parts in ((0,0),(1,3),(2,2),(0x7f,0x40)):
            init()
            point=[0x80000000,0x7fc01234,rng.getrandbits(32)]
            struct.pack_into('<III',raw,64,*point)
            emit([((95+idx)<<24)|(typ<<8)|parts]+[((99+idx*3+k)<<24)|(x>>8) for k,x in enumerate(point)])
            yield row('setDisplayLight',(lst,slot,typ,parts,origin+64),'light-vector')
            init()
            colour=rng.getrandbits(32)
            emit([((144+idx*3)<<24)|(colour&0xffffff)])
            yield row('setDisplayLightColor',(lst,slot,colour),'light-colour')
    for w,h in ((0,272),(1,1),(63,320),(64,240),(65,271),(129,272),(480,272),(512,272),(1024,512)):
        for mask in range(8):
            init(WIDTH+shift-8,640)
            struct.pack_into('<II',raw,8,w,h)
            rgba,z=rng.getrandbits(32),rng.randrange(65536)
            n=(w+63)//64
            addr=top-n*24
            primitive(addr,2*n,0x11c,mask)
            for x in range(0,w,64):
                for v in (rgba,x,z,rgba,h<<16|min(x+64,w),z):
                    word(addr,v)
                    addr+=4
            yield row('clearBuffers',(lst,mask&1,mask>>1&1,mask>>2,rgba,z),'clear')
    for wide in (1,2,31,32,33,63,64,65,191,257,480,512):
        for x0,x1 in ((0,480),(-11,301),(639,-5),(17,17)):
            init()
            a,b,u,v,z=11,285,7,9,rng.randrange(65536)
            n=(wide+31)//32
            addr=top-20*n
            primitive(addr,2*n,0x102)
            step=int(32*(x1-x0)/wide)
            for j in range(n):
                right=(j+1)*32
                endX=x1 if right>=wide else x0+step*(j+1)
                for k in (u+32*j,v,x0+j*step,a,z,u+min(right,wide),277,endX,b,z):
                    edits.append((addr,k&0xffff,2))
                    addr+=2
            yield row('drawScaledStrips',(lst,x0,a,u,v,x1,b,u+wide,277,z),'scaled-strips')
    for sizeA,sizeB in product((0,1,3,8),repeat=2):
        init()
        pool=[origin+400+i*4 for i in range(10)]
        waiting=pool[:sizeA]
        active=pool[2:2+sizeB]
        for offset,values,p in ((4,waiting,origin+192),(16,active,origin+280)):
            struct.pack_into('<III',raw,32+offset,p,p+len(values)*4,p+40)
            struct.pack_into('<'+'I'*len(values),raw,p-origin,*values)
        yield row('groupCount',(lst,),'count-members',sizeA+sizeB)
        for p in (0,*pool):
            yield row('groupContains',(lst,p),'find-member',int(p in waiting or p in active))

def replay(n):
    m,engine,s,targets=start(n)
    assert (s['displayWidth'],s['displayHeight'])==(WIDTH,WIDTH+4)
    seen=[];store=m.store;sp=m.r[29];gp=m.r[28]
    def capture(p,x,width=4):
        if not sp-8192<=p<sp+128:seen.append((p,x&((1<<(8*width))-1),width))
        store(p,x,width)
    m.store=capture
    counts=Counter();calls=Counter();details=[]
    for j,c in enumerate(fixtures()):
        seen.clear()
        m.put(c.address,c.before)
        assert len(c.args)<=10
        m.put(sp,struct.pack('<II',*list(c.args[8:]),*([0]*max(0,2-len(c.args[8:])))))
        value=m.run(s[c.name],*c.args[:8])
        where=(j,c.name,c.args,c.group)
        assert c.result is None or value==c.result,(where,hex(value),hex(c.result))
        if tuple(seen)!=c.writes:
            delta=next((k for k,(a,b) in enumerate(zip(seen,c.writes)) if a!=b),min(len(seen),len(c.writes)))
            raise AssertionError((where,delta,seen[delta:delta+2],c.writes[delta:delta+2]))
        assert m.get(c.address,len(c.before))==c.after and gp==m.r[28] and sp==m.r[29],where
        details.append((c.name,c.args,sha(c.before),sha(c.after),c.result,c.writes))
        counts[c.group]+=1;calls[c.name]+=1
    cov=coverage(m,s,targets,BODIES)
    assert len(cov['matched'])==len(BODIES)
    return dict(**cov,cases=digest(details),calls=dict(calls),tests=dict(counts),
                scripts={p.name:filehash(p) for p in (Path(__file__),Path(projection_checks.__file__))},
                scope='Isolated CPU memory and stores. No submitted GE work or rendered pixels. Positive texture extent.')
if __name__=='__main__':run('display-state',replay)
