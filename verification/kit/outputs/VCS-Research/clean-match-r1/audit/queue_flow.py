"""Independent proof for the shared upper constants in the US message and motion code.

Build a predecessor graph of every instruction and delay slot. A use must
trace exclusively to its own upper constant. No compiler reader, primary
binding table, primary control-flow implementation or lifted VM is imported.
"""
from collections import defaultdict, Counter
from disc import require
from snc_check import number
from layout import BASE
import struct

OWNERS={
    0x08a06d3c:'beginViewBuffer',
    0x08af3d68:'scriptPauseTimer',
    0x08af1804:'scriptPrioritySilentOne',0x08af190c:'scriptPrioritySilentTwo',
    0x08af1f0c:'scriptLabelLength',0x08af2004:'scriptDistrictLabel',
    0x08af21ec:'writeScreenLabelMarked',0x08af23dc:'setScreenLabelAttribute',
    0x08890dc0:'callViewList',0x08b609e4:'linkArrayScope',
    0x08aee610:'prepareImmediate',0x08aee8e0:'drawImmediateIndexed',0x08aeea94:'changeImmediateFormat',
    0x08987efc:'dropMotionTrack',0x08987f80:'setPrimaryTrack',0x08988000:'setAlternateTrack',
    0x08ab8bac:'advanceMessages',0x08ab8e04:'displayMessages',0x08aba384:'postLabelPair',
    0x08aba450:'removePrint',0x08abaad8:'showMarkedMessage',0x08abab74:'rememberLabel',
    0x08af0168:'writeScreenLabel',0x08af035c:'scaleScreenLabel',0x08af03d0:'colourScreenLabel',
    0x08af049c:'flagScreenLabel',0x08af0518:'flagScreenLabelTwo',0x08af0594:'wrapScreenLabel',
    0x08af060c:'flagScreenLabelFour',0x08af0688:'flagScreenLabelSixteen',
    0x08af0bc0:'flagScreenLabelSixtyFour',0x08af0da8:'setScreenLabelMode',
    0x08af0dfc:'writeScreenNumber',0x08af0f98:'writeScreenNumbers',
    0x08af0704:'scriptBigTwo',0x08af080c:'scriptBigThree',0x08af0914:'scriptPrintPair',
    0x08af1484:'scriptPrintIfEnabled',0x08af15cc:'scriptPrintMarkedIfEnabled',
    0x08af1714:'scriptPrintSilent',
}
for site in (0x08ab8f3c,0x08ab9068,0x08ab9160,0x08ab9c74,0x08ab9de8,0x08ab9f28):
    OWNERS[site]='postLabel_%08x'%site

POSITION={
    0x08aee694:(9,7,0),0x08aee6b8:(49,13,0),0x08aee6c4:(49,15,4),0x08aee6cc:(49,17,8),
    0x08aeeac0:(49,13,0),0x08aeeac8:(49,15,4),0x08aeead8:(49,17,8),
}

# Absolute target names from the US inventory. Segment-relative addends and
# runtime addresses are recomputed from the independent PRX reader below.
OBJECTS=dict(collisionHeap=0x08bc7cf0,scriptParameters_08bc7408=0x08bc7408,
             bigQueue=0x08bf9360,printQueue=0x08bf9960,messages=0x08be4668,screenLabels=0x08bf7d40)
SMALL=dict(labelService=0x08baf748,screenLabelCount=0x08bb3c92,screenLabelMode=0x08bb3c94,
           D_08bb3b4c=0x08bb3b4c,scriptBuffer=0x08baab84,
           service_08bb3438=0x08bb3438,service_08bb3454=0x08bb3454)
CALLS=dict(collectParameters_0886589c=0x0886589c,copyMessageLabel=0x08ab8a5c,
    createService_08b657e8=0x08b657e8,createService_08b65e44=0x08b65e44,
    empty_0887f7e8=0x0887f7e8,expandControls=0x08ab9a5c,expandMessage=0x08ab96bc,
    forgetField=0x0887f6b4,initLabelService=0x089f620c,insertNumbers=0x08abad24,
    postLabelPair=0x08aba384,postLabel_08ab9068=0x08ab9068,postLabel_08aba104=0x08aba104,
    radarTint=0x08a3550c,readByte_089c6d68=0x089c6d68,rememberLabel=0x08abab74,
    renderLabelState=0x0889e7c4,reserveObject_08abe278=0x08abe278,resolveLabel=0x089f6390,
    retainField=0x0887f5e4,showBigLabel=0x089baeb8,showPrint=0x089bb208,wideLength=0x08ab8a34)
OBJECTS.update(geDisplay=0x08bc7370,immediateMatrix=0x08e82ef0)
OBJECTS.update(viewCommands=0x08c60680,arrayScope=0x08ba47ec)
OBJECTS.update(client_08bf9ae0=0x08bf9ae0)
SMALL.update(viewListDirty=0x08bb3e40)
SMALL.update(district=0x08bb4058)
CALLS.update(writeScriptArguments=0x08862890,postLabel_08ab9de8=0x08ab9de8,
             writeWord_089bb280=0x089bb280,writeWord_089bb288=0x089bb288,
             writeWord_089bb290=0x089bb290,readWord_089babb4=0x089babb4,showDistrict=0x08953614)
SMALL.update(immediateVertices=0x08bb1db8,immediateCount=0x08bb1dbc,immediateFormat=0x08bb1dc0)
CALLS.update(copyList=0x089645dc,offsetVertices=0x08aee568,setImmediateMatrix=0x08aee49c,
             writeImmediateMatrix=0x08aee70c)

PRESENT=0x08a06d3c
PRESENT_CALLS={'sceKernelGetSystemTimeWide':0x08b73514,'sceKernelSysClock2USecWide':0x08b7343c,
               'sceGeDrawSync':0x08b73264,'delayThread':0x08b7340c,
               'sceDisplayWaitVblankStart':0x08b73224,'flushGraphics':0x08a076c4}
PRESENT_DATA={0x08bafb00:'presentNumber',0x08bafad0:'showIndex',0x08bafb14:'frameBufferIndex',
              0x08bafb50:'displayPaused',0x08bafac9:'listBusy',0x08bafb04:'listBuffers',
              0x08bafb0c:'drawOffset',0x08bafb1c:'depthBuffer',0x08bafb40:'bufferStride',
              0x08bafb34:'pixelFormat',0x08bafb44:'frameElapsed'}

def presentation(net,words,refs):
    """Prove every use of a noncanonical GP from its incoming graph."""
    events=[(i,n) for i,t,n in refs if t==7]
    fixed={i:n for i,n in events}
    require(len(events)==len(fixed)==23 and list(fixed)==sorted(fixed),'display GP inventory')
    sites={
        104:('listBusy',36,4,96,None,100),
        320:('listBusy',36,4,312,None,316),
        352:('listBusy',40,4,344,None,348),
        364:('listBuffers',35,4,344,356,360),
        520:('drawOffset',35,6,496,508,516)}
    for use,(label,op,t,selector,scale,add) in sites.items():
        w=words[use//4]
        require(fixed.get(use)==label and w>>26==op and w>>16&31==t,'wrong selected array')
        idx=words[selector//4]
        require(fixed.get(selector)==('frameBufferIndex' if label=='drawOffset' else 'showIndex')
                and idx>>21==35*32+28,'wrong show or colour index')
        index=idx>>16&31
        if scale:
            ins=words[scale//4]
            require(ins>>16==index and ins&2047==128,'scale by word')
            reaches(net,selector//4,scale//4,index)
            index=ins>>11&31
        calc=words[add//4]
        dst=w>>21&31
        require(calc>>16==28*32+index and calc&2047==33 and calc>>11&31==dst,'add gp')
        reaches(net,(scale or selector)//4,add//4,index)
        reaches(net,add//4,use//4,dst)
    return set(sites)

def graph(values):
    exits={};writes={};delay=set();outgoing=defaultdict(set)
    for j,w in enumerate(values):
        op=w>>26
        a,b,d=w>>21&31,w>>16&31,w>>11&31
        if w==0x03e00008:
            exits[j]=()
        elif op==3:
            exits[j]=(j+2,)
        elif op in {4,5,20,21} or op==1 or w>>21==0x228:
            require(op in (4,5,20,21) or b in (0,1),'conditional link or FP condition')
            target=j+1+int.from_bytes((w&65535).to_bytes(2,'little'),'little',signed=True)
            successors=[]
            if a!=b or op not in (5,21):successors.append(target)
            if a!=b or op not in (4,20):
                if op in (20,21):outgoing[j].add(j+2)
                else:successors.append(j+2)
            exits[j]=tuple(successors)
        elif op in (9,10,12,13,15,32,35,36,37):
            writes[j]=b
        elif op==0 and w&63 in {0,2,3,33,35,36,37,42,43}:
            writes[j]=d
        else:
            require(op in (40,41,43,49,57) or w>>21 in (0x224,0x230)
                    or (w>>21==0x234 and (w&63)==32),'unknown instruction')
    # No external jump into a delay slot is part of this reviewed population.
    for j in exits:
        require(j+1<len(values) and j+1 not in exits,'invalid delay')
        delay.add(j+1)
    for j,w in enumerate(values):
        if j in exits:
            if exits[j] or w>>26 not in (20,21):outgoing[j].add(j+1)
        elif j in delay:
            for dest in exits[j-1]:
                require(dest not in delay,'jump into delay')
                outgoing[j].add(dest)
        else:
            outgoing[j].add(j+1)
    visited=set()
    todo=[0]
    parents=defaultdict(set)
    while todo:
        index=todo.pop()
        if index in visited:continue
        require(0<=index<len(values),'escaping edge')
        visited.add(index)
        for nxt in outgoing[index]:
            parents[nxt].add(index)
            todo.append(nxt)
    after_calls={j+1 for j in exits if values[j]>>26==3}
    return parents,writes,after_calls,visited

def reaches(net,definition,consumer,r):
    parents,writes,after_calls,visited=net
    require(definition in visited and consumer in visited,'unreachable operand')
    todo=[consumer]
    seen=set()
    found=False
    while todo:
        index=todo.pop()
        if index in seen:continue
        seen.add(index)
        require(index!=0 and parents[index],'entry reaches a low without producer')
        for prev in parents[index]:
            if prev in after_calls:require(r in range(16,24),'volatile across call')
            if prev==definition:found=True
            else:
                require(writes.get(prev)!=r,'upper overwritten on incoming edge')
                todo.append(prev)
    require(found,'no producing path')

def assemble(src,pc,fn,symbols,load_base=None):
    if pc==0x08860c08:return render_defaults(src,pc,fn,symbols,load_base)
    if pc==0x08805630:return ge_defaults(src,pc,fn,symbols,load_base)
    require(number(symbols.get(OWNERS[pc]))==pc,'wrong shared-high owner')
    original=src.reference(pc)
    require(len(original)==len(fn.data),'owner length')
    n=len(original)//4
    values=struct.unpack('<%dI'%n,fn.data)
    off=pc-BASE
    fixups={i:src.info[off+i] for i in range(0,len(fn.data),4) if off+i in src.info}
    net=graph(values)
    indexed=presentation(net,values,fn.refs) if pc==PRESENT else set()
    image=bytearray(fn.data)
    producers={}
    consumers=Counter()
    targets={}
    fields={site:record for site,record in POSITION.items() if pc<=site<pc+len(original)}
    for i,k,name in fn.refs:
        require(0<=i<len(image) and i%4==0 and str(i) not in targets,'site')
        target=number(symbols.get(name))
        v=values[i//4]
        rs,rt=v>>21&31,v>>16&31
        require(target is not None,'unknown target')
        if pc+i in fields:
            load,dest,add=fields.pop(pc+i)
            require(k==7 and name=='immediateShift' and target==0x08bb3ba0 and i not in fixups,
                    'GP immediate shift')
            require((v>>26,rs,rt,v&65535)==(load,28,dest,add),'wrong lane or instruction')
            target+=add
            require(-32768<=target-src.gp<=32767,'immediate GP displacement')
            struct.pack_into('<H',image,i,(target-src.gp)%65536)
            targets[str(i)]=[k,name,target]
            continue
        require(not v&65535,'unsupported addend')
        if k==7:
            if pc==PRESENT:
                require(PRESENT_DATA.get(target)==name and (rs!=28)==(i in indexed),'display symbol')
                require(i not in fixups and -32768<=target-src.gp<=32767,'display GP displacement')
                field=(target-src.gp)&65535
                struct.pack_into('<I',image,i,v|field)
                targets[str(i)]=[k,name,target]
                continue
            elif name=='viewListDirty':
                require(pc==0x08890dc0 and {0:(36,4),112:(40,0)}.get(i)==(v>>26,rt),'view dirty byte')
            elif name=='district':
                require((pc,i,v>>26,rt)==(0x08af2004,20,9,19),'district base formation')
            else:require(v>>26 in (35,37,40,41,43),'GP width')
            require(SMALL.get(name)==target and rs==28,'GP object')
            require(i not in fixups and -32768<=target-src.gp<=32767,'GP site or range')
            field=(target-src.gp)&65535
        elif k==4:
            require((PRESENT_CALLS if pc==PRESENT else CALLS).get(name)==target and v==0x0c000000 and not target%4,'call identity')
            require(fixups.pop(i,None)==4,'call segment')
            if pc==PRESENT and name!='flushGraphics':
                library={'sceGeDrawSync':'sceGe_user','sceDisplayWaitVblankStart':'sceDisplay'}.get(name,'ThreadManForUser')
                stub=src.named['.sceStub.text.'+library]
                offset=target-BASE-stub.rva
                require(0<=offset<=stub.size-8 and not offset%8,'specific SDK stub entry')
            else:require(0<=target-BASE<len(src.text),'call target outside code')
            field=((target-BASE+(load_base or 0))>>2)&0x3ffffff
        else:
            require(k in (5,6) and OBJECTS.get(name)==target,'shared symbol')
            # Only the array bookkeeping pointer in the reviewed population
            # resides in the first segment. Preserve its actual PRX record.
            segment=0 if name=='arrayScope' else 1
            require((pc==0x08b609e4)==(segment==0),'array scope ownership')
            require(fixups.pop(i,None)==(segment<<16|k),'shared site, type or segment')
            offset=target-BASE-src.seg[segment].rva
            require(0<=offset<src.seg[segment].memory,'shared bounds')
            x=offset if load_base is None else target-BASE+load_base
            lo=int.from_bytes((x%65536).to_bytes(2,'little'),'little',signed=True)
            if k==5:
                require(name not in producers and v>>21==0x1e0 and 1<=rt<=25,'upper owner')
                producers[name]=(i//4,rt)
                field=(x-lo)//65536
            else:
                require(name in producers and v>>26 in (9,35,43,49),'lower owner')
                j,r=producers[name]
                require(rs==r and j<i//4,'low register or order')
                reaches(net,j,i//4,r)
                consumers[name]+=1
                field=lo&65535
        targets[str(i)]=[k,name,target]
        struct.pack_into('<I',image,i,v|field)
    require(not fields and not fixups and producers.keys()==consumers.keys() and
            (any(v>1 for v in consumers.values()) or pc in (0x08aee610,0x08aeea94)),
            'incomplete high/low assignment')
    expected=original if load_base is None else src.loaded(load_base)[off:off+len(original)]
    require(bytes(image)==expected,'full reference comparison at selected address')
    return bytes(image),targets

OWNERS[0x08805630]='writeGeDefaults'
def ge_defaults(src,pc,fn,symbols,load_base=None):
    """Prove the straight-line cursor recurrence and bind the exact REL sequence."""
    from hashlib import sha256
    require(pc==0x08805630 and number(symbols.get('writeGeDefaults'))==pc,'GE owner')
    require(load_base in (None,BASE,BASE+0x8000),'GE load address')
    display,flag=0x08bc7370,0x08baab5c
    require(number(symbols.get('geDisplay'))==display and number(symbols.get('geStateFlag'))==flag,
            'GE global identities')
    require(BASE==0x08804000 and src.gp==0x08bb1d60,'GE module base and GP')
    segment=src.seg[1]
    require(segment.rva==3825008 and segment.memory==3018164,'GE segment identity')
    relative=display-BASE-segment.rva
    require(0<=relative<=segment.memory-24 and 0<=flag-BASE-segment.rva<segment.memory,
            'GE cursor and flag bounds')
    delta=flag-src.gp
    require(-32768<=delta<=32767,'GE GP displacement')
    start=pc-BASE
    original=src.reference(pc)
    require(len(original)==len(fn.data)==1768 and
            sha256(original).hexdigest()=='b6324f149de7047b1390673f934d307a8830e341ba35b3a3050198d8b099f734',
            'GE stock identity')
    fix={i-start:k for i,k in src.info.items() if start<=i<start+len(original)}
    require(len(fix)==184 and fix.get(0)==65541 and all(k==65542 for i,k in fix.items() if i),
            'GE PRX fixup inventory')
    ordered=tuple(sorted([(i,k&65535,'geDisplay')for i,k in fix.items()]+[(1732,7,'geStateFlag')]))
    require(fn.refs==ordered and all(type(i)is int and type(k)is int for i,k,n in fn.refs),'GE REL order')
    roles={i:(k,n)for i,k,n in ordered}
    require(len(roles)==185 and roles.get(1764)==(6,'geDisplay'),'GE final delay slot')
    # One upper definition feeds all 183 low references. The only transfer
    # is jr ra with an intervening delay-slot store. Prove each instruction
    # and register lifetime directly without admitting other control flow.
    nominal=bytearray(fn.data)
    actual=bytearray(fn.data)
    target=relative if load_base is None else display-BASE+load_base
    destinations={}
    pointer=0
    phase=0
    regs={0:0}
    fp={}
    writes=[]
    for j,(w,) in enumerate(struct.iter_unpack('<I',fn.data)):
        i=4*j
        op,a,b,d=w>>26,w>>21&31,w>>16&31,w>>11&31
        imm=w&65535
        key=roles.get(i)
        if key is not None:
            kind,name=key
            require(imm==0,'GE REL addend')
            if kind==5:
                require(i==0 and w==0x3c040000,'GE upper definition')
                raw_field=(relative+0x8000)>>16
                field=(target+0x8000)>>16
            elif kind==6:
                require(i>0 and op in (35,43) and a==4 and 5<=b<=8,'GE low cursor operand')
                if op==35:
                    require(phase in (0,2),'GE current load')
                    regs[b]=('cursor',pointer)
                    phase+=1
                else:
                    require(phase==4 and regs.get(b)==('cursor',pointer+4),'GE current writeback')
                    pointer+=4
                    phase=0
                raw_field=relative&65535
                field=target&65535
            else:
                require(i==1732 and kind==7 and (op,a,b)==(40,28,0) and phase==3 and len(writes)==60,
                        'GE zero flag between Fog and the final texture function')
                raw_field=field=delta&65535
            destinations[str(i)]=[kind,name,flag if kind==7 else display]
            struct.pack_into('<H',nominal,i,raw_field)
            struct.pack_into('<H',actual,i,field)
        elif op==15:
            require(a==0 and b in (6,7),'GE constant upper')
            regs[b]=imm<<16
        elif op==9:
            require(a==b and b in (5,6,7) and b in regs,'GE add operand')
            value=regs[b]
            if isinstance(value,tuple):
                require(phase==3 and value==('cursor',pointer) and imm==4,'GE one-word advance')
                regs[b]=('cursor',pointer+4)
                phase=4
            else:
                regs[b]=(value+((imm^32768)-32768))&0xffffffff
        elif op==43:
            require(phase==1 and imm==0 and regs.get(a)==('cursor',pointer) and
                    type(regs.get(b))is int and pointer==len(writes)*4,'GE word sink')
            writes.append(regs[b])
            phase=2
        elif op==17:
            require((w&2047)==0 and d in (12,13),'GE scalar register')
            if a==4:
                require(b in (0,6) and type(regs.get(b))is int,'GE scalar input')
                fp[d]=regs[b]
            else:
                require(a==0 and b==5 and d in fp,'GE scalar output')
                regs[b]=fp[d]
        elif w==0x03e00008:
            require(i==1760 and phase==4 and len(writes)==61,'GE return and live delay slot')
        elif op==0 and (w&63)==2:
            require((a,b,d,w>>6&31)==(0,5,5,8) and type(regs.get(5))is int,'GE float24')
            regs[5]>>=8
        else:
            require(op==0 and (w&2047)==37 and a==d==5 and b in (6,7) and
                    type(regs.get(a))is type(regs.get(b))is int,'GE command composition')
            regs[d]=regs[a]|regs[b]
    require(pointer==244 and phase==0 and len(writes)==61,'GE complete command list')
    require(bytes(nominal)==original,'GE exact raw bound body')
    expected=original if load_base is None else src.loaded(load_base)[start:start+1768]
    require(bytes(actual)==expected,'GE exact load address')
    return bytes(actual),destinations

OWNERS[0x08860c08]='initializeRenderDefaults'
def render_defaults(src,pc,fn,symbols,load_base=None):
    """Audit the shared display pointer in the US initialization path."""
    from hashlib import sha256
    require(pc==0x08860c08 and BASE==0x08804000 and load_base in (None,BASE,BASE+0x8000),
            'render owner or base')
    require(src.gp==0x08bb1d60 and
            [(v.rva,v.memory)for v in src.seg]==[(0,3825004),(3825008,3018164)],'render segments')
    addresses=dict(initializeRenderDefaults=pc,sceneHeap=0x08bc7230,geDisplay=0x08bc7370,
        useViewMode=0x08a069dc,beginViewBuffer=0x08a06d3c,resetDisplayState=0x088e02c8,
        geStateFlag=0x08baab5c,clearBuffers=0x088dfe80,swapViewBuffer=0x08a06fe0,
        syncImages=0x08a07508,reserveObject=0x08abe278,baseListenerMethods=0x08ba92c4,
        displayListenerMethods=0x08ba92e4,onDisplayEvent=0x08b21284,
        growDisplayListeners=0x0886097c,freeObject=0x08abe2c0)
    require(all(number(symbols.get(k))==v for k,v in addresses.items()),'render symbol identities')
    start=pc-BASE
    original=src.reference(pc)
    require(len(original)==len(fn.data)==2212 and fn.start==600 and
            sha256(original).hexdigest()=='3a799b836293caef7947d99db81da352be945eaf80ec457cad36e0f536d7984f',
            'render stock and layout')
    require(sha256(fn.data).hexdigest()=='0d966624db92f7012e0451464742858222a9f87e7984c4fce3d79c7a8da347c2',
            'render complete unbound input')
    raw=struct.unpack('<553I',fn.data)
    fixed={52:'useViewMode',84:'useViewMode',92:'beginViewBuffer',108:'resetDisplayState',
           1900:'clearBuffers',1908:'swapViewBuffer',1916:'syncImages',1928:'reserveObject',
           2096:'growDisplayListeners',2176:'freeObject'}
    specs={i:(4,n,0)for i,n in fixed.items()}
    for h,l,n,seg,r,d in ((8,32,'sceneHeap',1,16,16),(100,104,'geDisplay',1,17,18),
                            (1944,1948,'baseListenerMethods',0,5,5),
                            (1956,1964,'displayListenerMethods',0,5,5),(1972,1976,'onDisplayEvent',0,5,5)):
        require(raw[h//4]==0x3c000000|(r<<16) and raw[l//4]==0x24000000|(r<<21)|(d<<16),
                'render split address')
        specs[h]=(5,n,seg)
        specs[l]=(6,n,seg)
    # Both mode branches join at the buffer call. The pointer formed in s2
    # reaches a0 in the delay slot and again before clearing. The callee
    # preserves s1 and s2 in distinct save slots on its 96-byte frame.
    require(raw[7]==0x10800009 and raw[15:17]==(0x10000007,0) and
            raw[24]==0 and raw[28]==raw[472]==0x02402025,'render join and pointer')
    callee=src.reference(addresses['resetDisplayState'])
    require(sha256(callee).hexdigest()=='5ee0969b11a53cba697fb4fdf96cd5b18d6c81264e4824f37d9de4343b6b6989'
            and struct.unpack_from('<I',callee)[0]==0x27bdffa0 and
            struct.unpack_from('<II',callee,12)==(0xafb10044,0xafb20048) and
            struct.unpack_from('<II',callee,5588)==(0x8fb10044,0x8fb20048) and
            struct.unpack_from('<II',callee,5604)==(0x03e00008,0x27bd0060),'render preserved registers')
    # A pass over the entire interval models the pointer value of each
    # temporary, including the integer destination of every mfc1.
    regs={}
    phase=0
    count=0
    conversions=0
    for i in range(116,1888,4):
        v=raw[i//4]
        op,a,b,c=v>>26,v>>21&31,v>>16&31,v>>11&31
        if op in (35,43) and a==17:
            require(v&65535==0 and 4<=b<=7,'render cursor operand')
            specs[i]=(6,'geDisplay',1)
            if op==35:
                require(phase in (0,2),'render paired pointer read')
                regs[b]=count*4
                phase+=1
            else:
                require(phase==4 and regs.get(b)==(count+1)*4,'render pointer update')
                phase=0
                count+=1
        elif op==43:
            require(phase==1 and regs.get(a)==count*4 and v&65535==0,'render command store')
            phase=2
        elif op in (9,13,15):
            require(4<=b<=8,'render address lifetime')
            if op==9 and a in regs:
                require(phase==3 and a==b and v&65535==4 and regs[a]==count*4,'render pointer increment')
                regs[b]+=4
                phase=4
            else:
                regs.pop(b,None)
        elif op==0:
            require(v&63 in (2,37) and 4<=c<=8,'render integer operation')
            regs.pop(c,None)
        elif op==17:
            require(a in (0,4,16),'render float operation')
            if a==0:
                require(4<=b<=8,'render mfc1 destination')
                conversions+=1
                regs.pop(b,None)
        elif op in (49,57):
            require(a==29 or (i==640 and v==0xe64c0010),'render float access')
        else:
            require(i==848 and v==0xa3800000,'render GP store or unexpected branch')
            specs[i]=(7,'geStateFlag',None)
    require(count==59 and phase==0 and conversions==15 and len(specs)==198,'render full cursor lifetime')
    ordered=tuple((i,k,n)for i,(k,n,g) in sorted(specs.items()))
    require(fn.refs==ordered and all(type(i)is type(k)is int for i,k,n in fn.refs),'render ordered ELF references')
    inventory=[(x-start,y)for x,y in src.info.items() if start<=x<start+2212]
    require(inventory==[(i,(g<<16)|k)for i,(k,n,g) in sorted(specs.items()) if g is not None],
            'render PRX order and targets')
    dest={}
    image=bytearray(fn.data)
    nominal=bytearray(fn.data)
    for i,k,n in ordered:
        v=raw[i//4]
        target=addresses[n]
        dest[str(i)]=[k,n,target]
        if k==4:
            require(v==0x0c000000 and target%4==0 and 0<=target-BASE<len(src.text),'render call target')
            off=target-BASE
            link=(off+(load_base or 0))>>2
            field=off>>2
            require(0<=link<1<<26,'render call reach')
        elif k==7:
            offset=target-src.gp
            require(-32768<=offset<32768 and i==848,'render GP range')
            field=link=offset&65535
        else:
            seg=src.seg[specs[i][2]]
            off=target-BASE-seg.rva
            require(0<=off<=seg.memory-4 and v&65535==0,'render data target or addend')
            def part(x):
                low=(x+32768)%65536-32768
                return low%65536 if k==6 else (x-low)//65536
            field=part(off)
            link=part(off if load_base is None else target-BASE+load_base)
        struct.pack_into('<I',nominal,i,v|field)
        struct.pack_into('<I',image,i,v|link)
    require(bytes(nominal)==original,'render raw binding')
    expected=original if load_base is None else src.loaded(load_base)[start:start+2212]
    require(bytes(image)==expected,'render loaded binding')
    return bytes(image),dest
