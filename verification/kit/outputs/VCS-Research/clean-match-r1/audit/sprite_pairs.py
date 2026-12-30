"""Second decoder for the three sprite builders. Follow the live upper
constant through the first use, position writes and final direct store.
"""
from disc import require,Invalid
from snc_check import number
from layout import BASE
import struct
BUFFER='radarVertexBuffer'
ADDRESSES={BUFFER:0x08bddfb0,'screenScaleX':0x08bb1f20,'screenScaleY':0x08bb1f24,'spriteDepth':0x08bb45dc}
# Word offsets and FP destinations from the independent object census.
KINDS={
    0x08af47c0:('setBoxVertices',125,[34,35,50],[(19,16),(20,17),(30,16)],(10,11,3)),
    0x08af49b4:('setQuadVertices',111,[1,4,22],[(3,0)],(10,11,8)),
    0x08af4b70:('setUvVertices',125,[19,27,41],[(7,4),(8,5),(16,7)],(11,9,3))
}
def operands(w):return w>>26,w>>21&31,w>>16&31,w>>11&31,w&63

def assemble(src,pc,fn,symbols,load_base):
    name,length,order,gp,regs=KINDS[pc]
    require(len(fn.data)==length*4 and number(symbols.get(name))==pc,'vertex owner or extent')
    code=bytearray(fn.data)
    words=struct.unpack('<%dI'%length,code)
    start=pc-BASE
    queue=[]
    bindings={}
    def track(i,t,n,field):
        require(n in symbols and number(symbols[n])==ADDRESSES[n],'vertex symbol '+n)
        require(not words[i]&65535,'vertex addend')
        struct.pack_into('<H',code,4*i,field%65536)
        queue.append((i*4,t,n))
        bindings[str(i*4)]=[t,n,ADDRESSES[n]]
    for (i,d),label in zip(gp,['screenScaleX','screenScaleY','spriteDepth'][-len(gp):]):
        require(operands(words[i])[:3]==(49,28,d),'vertex FP global')
        delta=ADDRESSES[label]-src.gp
        require(-32768<=delta<=32767,'vertex GP reach')
        track(i,7,label,delta)
    # The loader does not see GP relocations. Locate all relocation records
    # inside this function and require the precise segment pair and types.
    actual=[(i,src.info[start+4*i]) for i in range(length) if start+4*i in src.info]
    require(actual==list(zip(order,(65541,65542,65542))),'vertex PRX schedule')
    target=ADDRESSES[BUFFER]-BASE
    local=target-src.seg[1].rva
    require(0<=local<=src.seg[1].memory-64,'vertex destination bounds')
    addr=local if load_base is None else target+load_base
    lower=(addr+32768)%65536-32768
    upper=addr-lower
    hi,add,sh=order
    base,tmp,u=regs
    state={}
    for i in range(hi,sh+1):
        op,s,t,d,f=operands(words[i])
        if i==hi:
            require((op,s,t)==(15,0,base),'vertex high')
            track(i,5,BUFFER,upper//65536)
            state[t]=upper
        elif i==add:
            require((op,s,t)==(9,base,tmp) and state.get(s)==upper,'vertex pointer')
            track(i,6,BUFFER,lower)
            state[t]=state[s]+lower
        elif i==sh:
            require((op,s,t)==(41,base,u) and state.get(s)==upper,'vertex final store')
            track(i,6,BUFFER,lower)
            require(state.get(tmp)==addr==state[s]+lower,'vertex pointer equivalence')
        elif op==41:
            require(state.get(s)==addr and words[i]&65535 in (8,10,12),'intermediate vertex store')
        elif op==17 and s==0:
            state.pop(t,None)
        elif op==17 and (s==4 or s==16 and f in (0,2,13)):
            continue
        elif op==0 and s==0 and f in (0,3):
            state.pop(d,None)
        elif op==49 and i in {x for x,_ in gp}:
            continue
        elif op==15 and s==0:
            state.pop(t,None)
        else:raise Invalid('unexpected operation inside sprite pair')
    require(fn.refs==tuple(queue),'vertex object relocation order')
    return bytes(code),bindings
