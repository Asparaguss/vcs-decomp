"""Small-data components of six contiguous RGBA records in the US lighting path.
Each site specifies the access width, element and symbol separately.
"""
import struct
A='worldAmbient'
D='worldDirectional'
M='modelAmbient'
SA='scaledAmbient'
SD='scaledDirectional'
WHITE='defaultAmbient'
ADDRESSES={A:0x08bb3e70,M:0x08bb3e80,D:0x08bb3e90,SA:0x08bb3ea0,SD:0x08bb3eb0,WHITE:0x08babd44}
def load(name,*at):return [(pc,name,49,lane*4) for lane,pc in enumerate(at)]
def store(name,*at):return [(pc,name,57,lane*4) for lane,pc in enumerate(at)]
def pointer(pc):return [(pc,A,9,0)]
def alpha(name,pc):return [(pc,name,49,12)]
OWNERS={
 0x088b73ec:('uniformLighting',192,
    store(M,12,8,4)+store(A,24,20,16)+store(D,36,32,28)+pointer(48)+
    load(A,64,68,72,88)+load(D,128,132,136,152)),
 0x088b78cc:('scaleLighting',176,
    load(A,0,4,8)+load(D,16,24,36)+store(SA,44,48,56)+store(SD,64,72,88)+
    alpha(SA,100)+load(SD,120,124,128,144)),
 0x088b797c:('brightenLighting',208,
    load(D,8,24,56)+store(SA,40,48,68)+store(SD,100,108,120)+
    alpha(SA,132)+load(SD,152,156,160,176)),
 0x088b7a4c:('restoreLighting',140,load(A,8,12,16,28)+pointer(68)+load(D,76,80,84,96)),
 0x088b7af4:('setDefaultAmbient',60,load(WHITE,4,8,12,28)),
 0x088b7b30:('restoreAmbient',84,load(A,8,12,16,28)+pointer(68)),
 0x088b7b84:('applyModelAmbient',60,load(M,4,8,12,28))}
ADDENDS={(pc+i,s):v for pc,(_,_,fields) in OWNERS.items() for i,s,_,v in fields if v}
POINTERS={0x088b73ec:(52,116),0x088b78cc:(76,116),0x088b797c:(76,148),
          0x088b7a4c:(4,72),0x088b7af4:(0,),0x088b7b30:(4,),0x088b7b84:(0,)}

def check(pc,fn,symbols,require):
    if pc not in OWNERS:return
    owner,size,sites=OWNERS[pc]
    require(fn.name==owner and symbols.get(owner)==pc and len(fn.body)==size,'light colour owner')
    loads=[(i,k) for i,t,k in fn.relocs if t==7 and k not in ADDRESSES]
    require(loads==list(zip(POINTERS[pc],('ambientLight','directionalLight'))),'source light selection')
    for i,k in loads:
        require(symbols[k]==(0x08babd2c if k=='ambientLight' else 0x08babd30),'source light pointer')
    schedule=[(i,k) for i,t,k in fn.relocs if k in ADDRESSES and t==7]
    require(schedule==sorted((i,k) for i,k,op,add in sites),'lighting component order')
    for i,k,op,add in sites:
        require(symbols[k]==ADDRESSES[k] and add in (0,4,8,12),'typed light colour')
        w=struct.unpack_from('<I',fn.body,i)[0]
        require(w>>21==(op<<5|28) and w&65535==add,'light colour memory operation')
        require(op!=9 or w>>16&31==4,'colour pointer parameter')
