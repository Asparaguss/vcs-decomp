"""Independent one-to-many validation of the script array reference.
No project reader, primary binder or grouped operands are imported here.
"""
from disc import require
from snc_check import number
from layout import BASE
import struct

ARG=0x08bc7408

def applies(fn):
    return sum(k==6 for _,k,_ in fn.refs)>sum(k==5 for _,k,_ in fn.refs)

def shared(src,pc,fn,symbols,load_base):
    triplet=[(i,k,s) for i,k,s in fn.refs if k in (5,6)]
    require(len(triplet)==3 and [t for _,t,_ in triplet]==[5,6,6],'shared type count')
    [(hi,_,a),(ptr,_,b),(low,_,c)]=triplet
    require(a==b==c and a in ('scriptParameters','scriptParameters_08bc7408')
            and a in symbols and number(symbols[a])==ARG,'script array identity')
    require([i for i,k,n in fn.refs if n==a]==[hi,ptr,low]
            and 0<=hi<ptr<low<len(fn.data) and not (hi|ptr|low)&3,'shared identity or order')
    insns=list(struct.unpack('<%dI'%(len(fn.data)//4),fn.data))
    saved=(insns[hi//4]>>16)&31
    require(16<=saved<=23 and insns[hi//4]==0x3c000000+(saved<<16),'upper definition')
    require(insns[ptr//4]>>21==0x120+saved and insns[low//4]>>21==0x460+saved,
            'shared uses')
    # Decode the prefix backwards. Every branch, unrecognized operation or
    # non-preserving transfer fails the proof even if the REL sites agree.
    for j in range(low//4-1,-1,-1):
        if j==hi//4:continue
        w=insns[j]
        op=w>>26
        if op in (3,43):continue
        if op==0:
            require(w==0 or (w&63) in (0x21,0x25),'unexpected ALU transfer')
            reg=(w>>11)&31
        else:
            require(op in (9,13,15,35),'flow through shared base')
            reg=(w>>16)&31
        require(4*j<hi or reg!=saved,'clobbered saved base')
    for j in range(low//4+1,len(insns)):
        v=insns[j];op=v>>26
        require(op!=2 and (op or v&63 not in (8,9) or v==0x03e00008),'indirect path')
        if op in {1,4,5,6,7,20,21,22,23} or v>>21==0x228:
            dest=j+1+struct.unpack('<h',fn.data[j*4:j*4+2])[0]
            require(4*dest>low,'back edge across high definition')
    original=pc-BASE
    sites={i:src.info[original+i] for i in range(0,len(fn.data),4) if original+i in src.info}
    out=bytearray(fn.data);used={}
    for i,k,n in fn.refs:
        require(n in symbols and n and i%4==0 and 0<=i<=len(out)-4 and str(i) not in used,
                'invalid reference')
        target=number(symbols[n])
        value=insns[i//4]
        if k==7:
            off=target-src.gp
            require(i not in sites and (value>>21)&31==28 and value&65535==0
                    and -32768<=off<32768,'unresolved GP')
            bits=off&65535
        elif k==4:
            require(sites.pop(i,None)==4 and value in (0x08000000,0x0c000000)
                    and BASE<=target<BASE+0x36f6ac and target%4==0,'bad call')
            bits=(((load_base or 0)+target-BASE)//4)&0x3ffffff
        else:
            require(k in (5,6) and n==a and sites.pop(i,None)==0x10000+k
                    and value&65535==0,'operand/target segment')
            delta=target-BASE-src.seg[1].rva
            require(0<=delta<src.seg[1].memory,'data segment bounds')
            address=delta if load_base is None else target-BASE+load_base
            bits=((address+32768)//65536 if k==5 else address)%65536
        struct.pack_into('<I',out,i,value|bits)
        used[str(i)]=[k,n,target]
    require(not sites,'omitted script fixup')
    return bytes(out),used
