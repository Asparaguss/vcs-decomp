"""Allow only reviewed indexed references to the pair of in-flight GE lists.

showIndex is a runtime input, not a linker addend. Loads and stores use the
same signed linker displacement as an ordinary reference to element zero.
The loop has a separate byte and word stride. Binding always checks the real
relocation stream, target and instruction image after this structural test.
"""
import struct
TARGETS={'showIndex':0x08bafad0,'displayMemory':0x08bafac0,'drawResources':0x08bafb60,
         'slotCount':0x08bafab0,'listBusy':0x08bafac9}
# offset, name, opcode, addressing register, transferred register
MEMORY='displayMemory'
MODELS='drawResources'
SLOTS='slotCount'
INDEX='showIndex'
TARGETS.update(videoBase=0x08bafb28,listBuffers=0x08bafb04,queueStarted=0x08bafac8,
               finishedIndex=0x08bafb24,drawReturned=0x08bafaf4,sceneManager=0x08bb3448,
               pixelFormat=0x08bafb34,displayPaused=0x08bafb50,drawOffset=0x08bafb0c,
               bufferStride=0x08bafb40,drawWake=0x08bafaf0)
FIELDS={(0x08a06cb8,'listBuffers'):4,(0x08a07560,'listBusy'):1}
TARGETS.update(frameElapsed=0x08bafb44,presentNumber=0x08bafb00,frameBufferIndex=0x08bafb14,
               depthBuffer=0x08bafb1c)
OWNERS={
 0x08a06d3c:('beginViewBuffer',676,((4,'presentNumber',35,28,4),(8,INDEX,35,28,5),
        (16,'presentNumber',43,28,4),(68,'presentNumber',35,28,4),(72,'displayPaused',36,28,5),
        (84,INDEX,43,28,4),(88,INDEX,35,28,4),(92,'frameBufferIndex',43,28,4),(96,INDEX,35,28,4),
        (104,'listBusy',36,4,4),(300,'frameElapsed',49,28,14),(308,'frameElapsed',57,28,12),
        (312,INDEX,35,28,4),(320,'listBusy',36,4,4),(344,INDEX,35,28,5),(352,'listBusy',40,6,4),
        (364,'listBuffers',35,4,4),(416,'depthBuffer',35,28,4),(428,'bufferStride',35,28,6),
        (496,'frameBufferIndex',35,28,6),(504,'pixelFormat',35,28,7),(520,'drawOffset',35,6,6),
        (528,'bufferStride',35,28,9))),
 0x08a06ca0:('resetListBuffers',28,((0,'videoBase',35,28,4),(8,'listBuffers',43,28,4),
                                  (24,'listBuffers',43,28,4))),
 0x08a07508:('syncImages',256,((64,'queueStarted',36,28,4),(76,'listBusy',36,28,4),
                              (88,'listBusy',36,28,4),(200,'queueStarted',36,28,4))),
 0x08a07608:('finishViewBuffer',188,((20,'finishedIndex',43,28,4),(28,'drawReturned',43,28,5),
        (36,'listBusy',40,4,0),(40,'sceneManager',35,28,4),(64,'sceneManager',35,28,4),
        (84,'pixelFormat',35,28,6),(112,'displayPaused',36,28,4),(124,'finishedIndex',35,28,4),
        (128,'videoBase',35,28,5),(140,'drawOffset',35,4,4),(152,'bufferStride',35,28,5),
        (160,'pixelFormat',35,28,6),(164,'finishedIndex',43,28,16),(168,'drawWake',40,28,0))),
 0x08a073d8:('holdDisplayMemory',88,((0,INDEX,35,28,5),(40,INDEX,35,28,5),
                    (52,MEMORY,35,6,6),(64,INDEX,35,28,5),(76,MEMORY,43,5,4))),
 0x08a07430:('holdDrawResource',140,((24,INDEX,35,28,4),(64,INDEX,35,28,4),
                    (76,MODELS,35,5,5),(88,INDEX,35,28,4),(104,MODELS,43,4,16))),
 0x08a074bc:('holdDisplaySlot',76,((4,INDEX,35,28,5),(16,SLOTS,35,6,7),(44,SLOTS,43,6,7))),
 0x08a076c4:('flushGraphics',440,((100,'listBusy',36,4,4),(112,MODELS,35,21,16),
                    (216,MEMORY,35,21,5),(220,MODELS,43,21,4),(292,MEMORY,43,21,4),
                    (296,SLOTS,35,21,4),(336,SLOTS,35,21,4),(356,SLOTS,43,21,0)))}
# The two loads can be separated by register-only work. No supported index
# expression crosses a call or an incoming jump.
INDICES={0x08a073d8:((40,44,48,5,5,6),(64,68,72,5,5,5)),
         0x08a07430:((64,68,72,4,4,5),(88,96,100,4,4,4)),
         0x08a074bc:((4,8,12,5,6,6),)}

def bases(ref,pc,fn,symbols,require):
    if pc not in OWNERS:return {}
    owner,size,sites=OWNERS[pc]
    require(fn.name==owner and symbols.get(owner)==pc and len(fn.body)==size,'display GP owner')
    require(tuple((i,key) for i,t,key in fn.relocs if t==7)==tuple((i,k) for i,k,*_ in sites),'all display GP bindings')
    words=struct.unpack('<%dI'%(size//4),fn.body)
    raw=lambda i:words[i//4]
    def r(i,fn_,a,b,d,shift=0):
        w=raw(i)
        require((w>>26,w&63,w>>21&31,w>>16&31,w>>11&31,w>>6&31)==
                (0,fn_,a,b,d,shift),'display register expression')
    def imm(i,op,a,t,k):
        w=raw(i)
        require((w>>26,w>>21&31,w>>16&31,w&65535)==(op,a,t,k&65535),'display immediate')
    for off,name,op,rs,rt in sites:
        require(symbols.get(name)==TARGETS[name],'wrong display array')
        imm(off,op,rs,rt,FIELDS.get((pc+off,name),0))
    # Pin all non-relocation instructions controlling data flow, without
    # taking any input instruction or operand for the linked output.
    related={i for i,k,n in fn.relocs if k!=7}
    for i in range(0,size,4):
        if i not in related and all(i!=p[0] for p in sites):
            require(raw(i)==struct.unpack_from('<I',ref.text,pc-0x08804000+i)[0],'display flow')
    if pc==0x08a06d3c:
        # Two observations of the submitted bank around the wait, one
        # publication, then independently selected command and colour buffers.
        for place in (100,316):r(place,33,28,4,4)
        r(348,33,28,5,6)
        r(356,0,0,5,4,2)
        r(360,33,28,4,4)
        r(508,0,0,6,6,2)
        r(516,33,28,6,6)
    elif pc==0x08a07608:
        # A callback byte is cleared at the incoming id. Reload the persisted
        # id after the service calls and scale by a word for the frame offset.
        r(32,33,28,4,4)
        r(132,0,0,4,4,2)
        r(136,33,28,4,4)
        r(148,33,5,4,4)
    elif pc==0x08a06ca0:
        imm(4,15,0,5,4)
        imm(12,9,5,5,0x4000)
        r(16,33,4,5,4)
        r(20,8,31,0,0)
    elif pc==0x08a07508:
        # Both busy flags and the same queue flag are checked above.
        require(sum(1 for _,n,_,_,_ in sites if n=='listBusy')==2,'busy flags')
    elif pc in INDICES:
        for load,scale,add,reg,temp,dest in INDICES[pc]:
            imm(load,35,28,reg,0)
            if scale-load==8:r(load+4,37,0,0,6)
            r(scale,0,0,reg,temp,2)
            r(add,33,28,temp,dest)
        if pc==0x08a074bc:
            # One bank has 16 indices. Each entry is four bytes.
            r(24,0,0,5,5,6)
            r(28,0,0,7,9,2)
            imm(36,9,7,7,1)
    else:
        imm(68,13,0,30,0)
        r(80,37,28,0,21)
        r(96,33,28,30,4)
        imm(364,9,30,30,1)
        imm(368,9,4,4,64)
        imm(372,9,20,20,4)
        imm(376,9,21,21,4)
        imm(380,10,30,5,2)
        imm(384,5,5,0,(96-388)//4)
        imm(388,43,29,4,0)
    return {i:rs for i,_,_,rs,_ in sites}
