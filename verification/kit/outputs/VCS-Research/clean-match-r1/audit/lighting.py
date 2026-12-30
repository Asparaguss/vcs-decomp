"""Independent, range-based check of US lighting data references."""
from snc_check import number
from layout import BASE
from disc import require
from dataclasses import replace
import struct
ENTRIES={0x088b73ec:'uniformLighting',0x088b78cc:'scaleLighting',0x088b797c:'brightenLighting',
         0x088b7a4c:'restoreLighting',0x088b7af4:'setDefaultAmbient',
         0x088b7b30:'restoreAmbient',0x088b7b84:'applyModelAmbient'}

def verify(src,pc,fn,symbols,base,ordinary):
    require(number(symbols.get(ENTRIES[pc]))==pc,'lighting owner')
    stock=src.reference(pc)
    require(len(stock)==len(fn.data),'colour owner length')
    section=src.named['.sbss']
    rgb=section.rva+BASE+0x9f0
    require(rgb==0x08bb3e70 and rgb+80<=BASE+section.rva+section.size,'colour storage')
    white=0x08babd44
    data=src.named['.sdata']
    require(0<=white-BASE-data.rva<=data.size-16,'default RGBA in small data')
    names=['worldAmbient','modelAmbient','worldDirectional','scaledAmbient','scaledDirectional']
    slots={rgb+16*i:k for i,k in enumerate(names)}
    slots[white]='defaultAmbient'
    arrays={p+offset:(name,p,offset) for p,name in slots.items() for offset in range(0,16,4)}
    # Discover each operand in the actual PRX first. Do not rely on the
    # compiler to tell us which sites or members have nonzero addends.
    affected={}
    pointers={}
    for i,(ins,) in enumerate(struct.iter_unpack('<I',stock)):
        if ins>>21==(35<<5|28):
            address=src.gp+struct.unpack_from('<h',stock,i*4)[0]
            require(address in (0x08babd2c,0x08babd30),'unrecognized lighting pointer')
            pointers[i*4]='directionalLight' if address==0x08babd30 else 'ambientLight'
        op=ins>>26
        if ins>>21&31!=28 or op not in (9,49,57):continue
        disp=struct.unpack_from('<h',stock,i*4)[0]
        if src.gp+disp not in arrays:continue
        name,p,lane=arrays[src.gp+disp]
        if op==9:require(lane==0 and name==names[0] and ins>>16&31==4,'colour pointer')
        if op==57:require(lane!=12 and p!=white,'write RGB only')
        affected[i*4]=(ins>>16,name,p,lane)
    require(affected and len(set(i for i,_,_ in fn.refs))==len(fn.refs),'missing or repeated lighting site')
    require([i for i,t,n in fn.refs if t==7 and n in slots.values()]==list(affected),'light GP sequence')
    require(pointers and [(i,n) for i,t,n in fn.refs if t==7 and i not in affected]==list(pointers.items()),'destination light labels')
    output=bytearray(fn.data)
    bound={}
    for i,t,n in fn.refs:
        if i not in affected:continue
        mode,name,p,lane=affected[i]
        require(n==name and number(symbols.get(n))==p and t==7,'wrong colour object')
        w=struct.unpack_from('<I',fn.data,i)[0]
        require(w>>16==mode and w&65535==lane and pc+i-BASE not in src.info,'wrong channel')
        resolved=p+lane
        require(-32768<=resolved-src.gp<=32767,'signed colour range')
        struct.pack_into('<h',output,i,resolved-src.gp)
        bound[str(i)]=[7,name,resolved]
    keep=tuple(r for r in fn.refs if r[0] not in affected)
    body,remaining=ordinary(pc,replace(fn,refs=keep,data=bytes(output)),symbols,base)
    check=stock if base is None else src.loaded(base)[pc-BASE:pc-BASE+len(stock)]
    require(body==check and not remaining.keys()&bound.keys(),'unmatched colour image')
    remaining.update(bound)
    return body,remaining
