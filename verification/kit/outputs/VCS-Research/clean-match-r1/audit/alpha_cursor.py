"""Independent, single-owner loader for the saved alpha display cursor."""
from disc import require
from snc_check import number
from layout import BASE
import struct
OWNER=0x0894628c
POINTER=0x08bc7370
DRAW=0x0895bba4

def assemble(src,pc,fn,symbols,load_base):
    require(pc==OWNER and len(fn.data)==23*4,'alpha routine extent')
    for name,val in [('drawAlphaLevel',OWNER),('drawDefaultLevel',DRAW),('geDisplay',POINTER)]:
        require(number(symbols.get(name))==val,'alpha declaration '+name)
    ins=struct.unpack('<23I',fn.data)
    # Walk the linear body. Require one saved pointer reaching every memory use.
    # No out-of-line branch is allowed before the final return.
    role={5:(35,6),7:(35,5),11:(43,5),12:(35,4),16:(35,4),18:(43,4)}
    trace=[]
    saved=live=restored=False
    for j,w in enumerate(ins):
        op,base,rt,rd,imm=w>>26,(w>>21)&31,(w>>16)&31,(w>>11)&31,w&65535
        if j==2:
            require((op,base,rt,imm)==(43,29,16,0),'store s0')
            saved=True
        elif j==4:
            require(saved and (op,base,rt,imm)==(15,0,16,0),'load s0 high')
            trace.append((j*4,5,'geDisplay'))
            live=True
        elif j in role:
            require(live and (op,rt)==role[j] and base==16 and imm==0,'cursor base or use')
            trace.append((j*4,6,'geDisplay'))
        elif j==10:
            require(w==3<<26 and live and ins[11]>>26==43,'direct draw call and delay')
            trace.append((j*4,4,'drawDefaultLevel'))
        elif j==19:
            require(live and (op,base,rt,imm)==(35,29,16,0),'s0 restore')
            restored=True
            live=False
        elif j==21:
            require(restored and w==0x03e00008,'final return')
        elif j in (0,22):
            require((op,base,rt,imm)==(9,29,29,16 if j else 65520),'frame and delay')
        elif j in (8,20):
            require((op,base,rt,imm)==(43 if j==8 else 35,29,31,4),'return address')
        else:
            require(base in (0,4,5,6) and rt in (4,5,6) and
                    (op in (9,15,43) or op==0 and rd==5 and w&63==37),'untracked flow')
    require(tuple(trace)==fn.refs,'alpha ELF order or identity')
    start=pc-BASE
    fix={i:src.info[start+i] for i in range(0,len(fn.data),4) if start+i in src.info}
    require(len(fix)==len(trace),'alpha PRX site count')
    out=bytearray(fn.data)
    used={}
    for i,kind,name in trace:
        bank=int(name=='geDisplay')
        require(fix.pop(i,None)==bank*65536+kind,'alpha PRX section and type')
        va=number(symbols[name])
        local=va-BASE-src.seg[bank].rva
        require(0<=local<src.seg[bank].memory,'alpha target section bounds')
        target=local if load_base is None else va-BASE+load_base
        if kind==4:
            require(target%4==0,'unaligned callback')
            new=target//4%0x4000000
        elif kind==5:
            new=((target+32768)//65536)%65536
        else:new=target%65536
        struct.pack_into('<I',out,i,ins[i//4]+new)
        used[str(i)]=[kind,name,va]
    high=struct.unpack_from('<H',out,16)[0]
    target=POINTER-BASE+(load_base if load_base is not None else -src.seg[1].rva)
    for j in role:
        low=struct.unpack_from('<h',out,4*j)[0]
        require(high*65536+low==target,'alpha carry mismatch')
    return bytes(out),used
