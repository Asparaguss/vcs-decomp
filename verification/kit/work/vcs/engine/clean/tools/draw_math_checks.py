"""Isolated authored controls for screen coordinates, sampled pad state and affine transforms."""
from cpu_cases import *
from random import Random

BODIES=('placeRow','setImmediateMatrix','previousStickX','previousStickY',
        'stickX','stickY','heldUp','jumpHeld','heldLeft','heldRight','delayedX','delayedY')
SHIFT=0x08bade60
SHIFTED=True

def fixtures(shift=0):
    rng=Random(0x484efc8)
    def row(fn,raw,args,changes,label,ret=None,region=AREA):
        after=bytearray(raw)
        for site,val,width in changes:
            assert 0<=site-region<=len(raw)-width
            after[site-region:site-region+width]=val.to_bytes(width,'little')
        return Case(fn,region,args,bytes(raw),bytes(after),tuple(changes),label,ret)
    for i in range(72):
        raw=bytearray(rng.randbytes(224))
        dest=AREA+96
        src=(0,AREA+16,dest)[i%3]
        values=[bits(rng.randint(-20000,20000)/64) for _ in range(16)]
        # Include the two signs of zero and finite extreme normal values.
        values[i%16]=[0x80000000,0x00800000,0x7f7fffff,0x3f800000][i%4]
        if src:struct.pack_into('<16I',raw,src-AREA,*values)
        expect=[bits(float(j%5==0)) for j in range(16)]
        if src:
            for j in range(16):
                if j%4!=3:expect[j]=values[j]
            order=[4*j+k for j in range(4) for k in (0,1,3,2)]
        else:order=range(16)
        yield row('setImmediateMatrix',raw,(dest,src),[(dest+4*j,expect[j],4) for j in order],
                  ('identity','affine','in-place')[i%3])
    half=lambda x:int(x)&65535
    for direction,j in product((0,1,2,3,4,5,-1),range(28)):
        raw=bytearray(rng.randbytes(416))
        menu=AREA+16;pos=AREA+288;dx=AREA+352;dy=AREA+364
        x=(479,0,-12,65535,65530,301,17)[j%7]
        y=(0,271,-2,65520,200,-256,71)[j%7]
        w=79+j;h=37+j
        index=j%8
        line=(0,1,11,255)[j%4]
        gap=(-5,0,1,6,9,10,12)[j%7]
        extra=(0,1,2,3)[(j//2)%4]
        delta=fp((-0.75,0.25,1.5,15.875,256.5,65535.25,-2.5)[j%7])
        step=fp((j*37-125)/8)
        struct.pack_into('<4i',raw,16+12,x,y,w,h)
        struct.pack_into('<i',raw,16+0xb8,direction)
        struct.pack_into('<f',raw,16+0xc0,delta)
        struct.pack_into('<i',raw,16+0xcc,gap)
        struct.pack_into('<III',raw,16+0xd4,pos,pos+32,pos+32)
        struct.pack_into('<f',raw,pos-AREA+4*index,step)
        raw[16+0xec]=line
        pitch=index*(line+gap)+extra*line
        px,py=0,0
        if direction==0:px,py=half(fp(half(fp(x+w-delta))+step)),half(y)
        if direction==1:px,py=half(fp(half(fp(x+delta))-step)),half(y)
        if direction==2:px,py=half(x),half(half(fp(y+h-delta))+pitch)
        if direction==3:px,py=half(x),half(half(fp(y+delta))-pitch)
        if direction==4:px,py=half(x),half(fp(half(y+pitch)+delta))
        yield row('placeRow',raw,(menu,index,dx,dy,extra),[(dx,px,4),(dy,py,4)],'direction-'+str(direction))
    base=SHIFT+shift-32
    pad=base+64
    clamp=lambda x:x&0xffffffff
    for alternate,j in product((0,1,255),range(16)):
        raw=bytearray(rng.randbytes(256))
        raw[32]=alternate
        def put(at,fmt,*args):struct.pack_into('<'+fmt,raw,64+at,*args)
        status=(-1,0,6,7)[(j//2)%4]
        mode=(0,1,2,3,4,5,0,1)[j%8]
        delay=j%10
        disabled=int(j%5==3)
        put(0,'h',status);put(0x90,'i',delay);put(0x96,'H',mode);put(0x9a,'H',disabled)
        edge=[-32768,32767,0,-1,1,127,-128,255,6,3,-7,7,-4,4,281,-501]
        axis=[]
        for offset in (2,0x34):
            vals=[edge[(i+j+offset)%16] for i in range(10)]
            put(offset,'hh',*vals[:2]);put(offset+16,'8h',*vals[2:])
            x,y,up,down,left,right,*other=vals
            axis.append((int((right-left)/2),int((down-up)/2)) if alternate else (x,y))
            if offset==2:buttons=other if alternate else [up,down,left,right]
        for k,name in enumerate(('stickX','stickY','previousStickX','previousStickY')):
            yield row(name,raw,(pad,),[],'button-axis' if alternate else 'stick-axis',clamp(axis[k//2][k%2]),base)
        for name,value in zip(('heldUp','jumpHeld','heldLeft','heldRight'),buttons,strict=True):
            yield row(name,raw,(pad,),[],'alternate' if alternate else 'ordinary',clamp(value),base)
        for k,name in enumerate(('delayedX','delayedY')):
            field=0x66+20*k
            if disabled or status>=7 or mode>=4:
                changed=[];value=0
            else:
                changed=[(pad+field,axis[0][k]&65535,2)]
                value=axis[0][k] if not delay else struct.unpack_from('<h',raw,64+field+delay*2)[0]
            yield row(name,raw,(pad,),changed,'history' if changed else 'blocked',clamp(value),base)

def replay(n):
    assert read(OUT/f'build-{n:04d}/symbols.json')['D_08bade60']==hx(SHIFT)
    return check_cases(n,fixtures(),BODIES,[Path(__file__)],
        'Finite affine and row cases, signed axes, mode and history slots. No real input, original pad or pixels.')
if __name__=='__main__':run('draw-math',replay)
