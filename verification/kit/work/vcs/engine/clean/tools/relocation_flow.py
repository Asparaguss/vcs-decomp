"""Checked LUI consumers for motion tracks, script labels and display queues.

Sites are function-relative bytes. Each tuple names the symbol, producer,
base GPR and all low consumers (offset, opcode, target or source register).
The binder still verifies every actual PRX site and the complete function.
"""
import struct

# BEGIN SITES
ADDRESSES={
    'client_08bf9ae0':0x08bf9ae0,
    'viewCommands':0x08c60680,
    'arrayScope':0x08ba47ec,
    'geDisplay':0x08bc7370,
    'immediateMatrix':0x08e82ef0,
    'collisionHeap':0x08bc7cf0,
    'bigQueue':0x08bf9360,
    'printQueue':0x08bf9960,
    'messages':0x08be4668,
    'scriptParameters_08bc7408':0x08bc7408,
    'screenLabels':0x08bf7d40,
}
OWNERS={
    0x08a06d3c:('beginViewBuffer',676,[('geDisplay',24,17,[
        (64,9,16),(388,43,4),(408,43,4),(440,35,9),(456,35,7),
        (480,43,7),(492,35,4),(512,43,4),(544,35,5),(556,43,5),
        (568,35,4),(592,43,4),(604,35,4),(616,43,4),(624,35,4),(632,43,4)])]),
    0x08af3d68:('scriptPauseTimer',84,[('scriptParameters_08bc7408',8,16,[(28,9,7),(32,35,5)]),
                  ('client_08bf9ae0',36,4,[(44,9,4)])]),
    0x08af1804:('scriptPrioritySilentOne',264,[('scriptParameters_08bc7408',144,19,[(148,9,20),(184,35,7)])]),
    0x08af190c:('scriptPrioritySilentTwo',264,[('scriptParameters_08bc7408',144,19,[(148,9,20),(184,35,7)])]),
    0x08af1f0c:('scriptLabelLength',248,[('scriptParameters_08bc7408',44,17,[(152,43,0),(168,35,4),(180,43,4)])]),
    0x08af2004:('scriptDistrictLabel',488,[('scriptParameters_08bc7408',152,16,[(172,9,7),(176,35,4)])]),
    0x08af21ec:('writeScreenLabelMarked',496,[('scriptParameters_08bc7408',20,18,[(32,9,19),(200,49,12)]),
                  ('screenLabels',212,18,[(220,9,18)])]),
    0x08af23dc:('setScreenLabelAttribute',96,[('scriptParameters_08bc7408',8,16,[(28,9,7),(60,35,5)]),
                  ('screenLabels',56,6,[(64,9,6)])]),
    0x08890dc0:('callViewList',124,[('viewCommands',8,4,[(12,9,4)]),
                  ('geDisplay',28,6,[(32,9,7),(44,35,9),(60,35,5),(80,43,5),(92,35,4),(104,43,4)])]),
    0x08b609e4:('linkArrayScope',68,[('arrayScope',0,7,[(4,35,8),(16,43,4)])]),
    0x08aee610:('prepareImmediate',252,[('geDisplay',44,5,[(48,9,7)]),
                  ('immediateMatrix',72,18,[(84,9,18)])]),
    0x08aee8e0:('drawImmediateIndexed',436,[
        ('geDisplay',52,20,[(56,35,4),(68,35,4),(72,9,19),(80,43,4),(160,35,7),
            (176,35,5),(188,43,5),(236,35,5),(260,43,5),(272,35,5),(280,43,5),
            (320,35,5),(340,43,5),(352,35,5),(360,43,5),(384,35,4),(396,43,4)]),
        ('immediateMatrix',84,6,[(104,9,6)])]),
    0x08aeea94:('changeImmediateFormat',132,[('immediateMatrix',16,4,[(24,9,17)])]),
    0x08987efc:('dropMotionTrack', 132, [('collisionHeap', 8, 18, [(20, 9, 17), (28, 35, 7), (76, 35, 6)])]),
    0x08987f80:('setPrimaryTrack', 128, [('collisionHeap', 4, 7, [(12, 9, 8), (20, 35, 7)])]),
    0x08988000:('setAlternateTrack', 128, [('collisionHeap', 4, 7, [(12, 9, 8), (20, 35, 7)])]),
    0x08ab8bac:('advanceMessages', 600, [('bigQueue', 4, 11, [(8, 9, 11)]), ('printQueue', 20, 4, [(292, 35, 5), (304, 9, 7), (336, 43, 0), (524, 35, 4)])]),
    0x08ab8e04:('displayMessages', 312, [('bigQueue', 36, 18, [(48, 9, 18)]), ('printQueue', 40, 17, [(52, 9, 16), (184, 35, 4)])]),
    0x08ab8f3c:('postLabel_08ab8f3c', 300, [('printQueue', 64, 5, [(76, 9, 4), (208, 35, 5)])]),
    0x08ab9068:('postLabel_08ab9068', 248, [('printQueue', 80, 5, [(84, 43, 19), (88, 9, 4), (148, 35, 5)])]),
    0x08ab9160:('postLabel_08ab9160', 392, [('printQueue', 64, 6, [(68, 35, 7), (72, 9, 5), (284, 43, 17)])]),
    0x08ab9c74:('postLabel_08ab9c74', 372, [('printQueue', 128, 6, [(140, 9, 7), (268, 35, 4)])]),
    0x08ab9de8:('postLabel_08ab9de8', 320, [('printQueue', 140, 5, [(144, 43, 23), (148, 9, 4), (204, 35, 5)])]),
    0x08ab9f28:('postLabel_08ab9f28', 476, [('printQueue', 128, 4, [(132, 35, 6), (140, 9, 5), (344, 43, 16)])]),
    0x08aba384:('postLabelPair', 204, [('printQueue', 84, 4, [(88, 43, 19), (92, 9, 4)])]),
    0x08aba450:('removePrint', 692, [('printQueue', 8, 18, [(16, 9, 19), (220, 43, 0), (404, 35, 4)])]),
    0x08abaad8:('showMarkedMessage', 156, [('printQueue', 8, 17, [(16, 9, 16), (44, 35, 4)])]),
    0x08abab74:('rememberLabel', 432, [('messages', 4, 3, [(8, 9, 2), (68, 43, 4), (184, 43, 4), (248, 43, 4), (388, 43, 4)])]),
    0x08af0168:('writeScreenLabel', 500, [('scriptParameters_08bc7408', 20, 18, [(32, 9, 19), (200, 49, 12)]), ('screenLabels', 212, 18, [(220, 9, 18)])]),
    0x08af035c:('scaleScreenLabel', 116, [('scriptParameters_08bc7408', 8, 16, [(16, 9, 17), (68, 49, 12)]), ('screenLabels', 64, 5, [(72, 9, 5)])]),
    0x08af03d0:('colourScreenLabel', 204, [('scriptParameters_08bc7408', 8, 16, [(16, 9, 17), (40, 35, 5)]), ('screenLabels', 136, 5, [(140, 9, 5)])]),
    0x08af049c:('flagScreenLabel', 124, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (64, 35, 6)]), ('screenLabels', 56, 4, [(60, 9, 4)])]),
    0x08af0518:('flagScreenLabelTwo', 124, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (64, 35, 6)]), ('screenLabels', 56, 4, [(60, 9, 4)])]),
    0x08af0594:('wrapScreenLabel', 120, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (68, 49, 13)]), ('screenLabels', 56, 5, [(60, 9, 5)])]),
    0x08af060c:('flagScreenLabelFour', 124, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (64, 35, 6)]), ('screenLabels', 56, 4, [(60, 9, 4)])]),
    0x08af0688:('flagScreenLabelSixteen', 124, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (64, 35, 6)]), ('screenLabels', 56, 4, [(60, 9, 4)])]),
    0x08af0704:('scriptBigTwo', 264, [('scriptParameters_08bc7408', 144, 19, [(148, 9, 20), (184, 35, 7)])]),
    0x08af080c:('scriptBigThree', 264, [('scriptParameters_08bc7408', 144, 19, [(148, 9, 20), (184, 35, 7)])]),
    0x08af0914:('scriptPrintPair', 348, [('scriptParameters_08bc7408', 252, 20, [(256, 9, 21), (284, 35, 5)])]),
    0x08af0bc0:('flagScreenLabelSixtyFour', 124, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (64, 35, 6)]), ('screenLabels', 56, 4, [(60, 9, 4)])]),
    0x08af0da8:('setScreenLabelMode', 84, [('scriptParameters_08bc7408', 8, 16, [(28, 9, 7), (32, 35, 4)])]),
    0x08af0dfc:('writeScreenNumber', 412, [('scriptParameters_08bc7408', 20, 18, [(32, 9, 19), (188, 49, 12), (308, 35, 6)]), ('screenLabels', 72, 22, [(80, 9, 22)])]),
    0x08af0f98:('writeScreenNumbers', 412, [('scriptParameters_08bc7408', 20, 18, [(32, 9, 19), (188, 49, 12), (304, 35, 5)]), ('screenLabels', 72, 22, [(80, 9, 22)])]),
    0x08af1484:('scriptPrintIfEnabled', 328, [('scriptParameters_08bc7408', 12, 20, [(28, 9, 21), (216, 35, 5)])]),
    0x08af15cc:('scriptPrintMarkedIfEnabled', 328, [('scriptParameters_08bc7408', 12, 20, [(28, 9, 21), (216, 35, 5)])]),
    0x08af1714:('scriptPrintSilent', 240, [('scriptParameters_08bc7408', 144, 19, [(148, 9, 20), (176, 35, 5)])]),
}
# END SITES

# Address formation and three separate float lanes. No general GP addends.
SHIFT={
    0x08aee610:((132,9,7,0),(168,49,13,0),(180,49,15,4),(188,49,17,8)),
    0x08aeea94:((44,49,13,0),(52,49,15,4),(68,49,17,8)),
}
def shift_lanes(pc,fn,symbols,require):
    observed=[i for i,k,n in fn.relocs if n=='immediateShift' and k==7]
    lanes=SHIFT.get(pc,())
    require(observed==[r[0] for r in lanes],'unexpected shift reference')
    if not lanes:return {}
    require(symbols.get('immediateShift')==0x08bb3ba0,'wrong immediate shift')
    for i,op,r,addend in lanes:
        w,=struct.unpack_from('<I',fn.body,i)
        require(w==op<<26|28<<21|r<<16|addend,'wrong GP vector component')
    return {i:a for i,_,_,a in lanes}

def dest(w,require):
    op=w>>26
    if op==0:
        require(w&63 in (0,2,3,33,35,36,37,42,43),'unreviewed integer effect')
        return (w>>11)&31
    if op in (9,10,12,13,15,32,35,36,37):return (w>>16)&31
    if op in (40,41,43,49,57):return 0
    if op==17 and (w>>21)&31 in (4,16):return 0
    if op==17 and (w>>21)&31==20 and w&63==32:return 0  # cvt.s.w
    require(False,'unsupported base lifetime instruction')

def prove(words,start,reg,uses,require):
    # A conditional path must not use a high value it skipped or overwrote.
    # A low load into the same GPR consumes its old value before replacing it.
    reached=set()
    work=[(0,False)]
    done=set()
    def step(i,live):
        require(0<=i<len(words),'missing delay slot')
        if i in uses:
            require(live,'low without live producer')
            reached.add(i)
        if i==start:return True
        clobber=dest(words[i],require)
        return live and clobber!=reg
    while work:
        i,live=work.pop()
        if (i,live) in done:continue
        done.add((i,live))
        require(0<=i<len(words),'flow escapes owner')
        w=words[i];op=w>>26;rs=w>>21&31;rt=w>>16&31
        if w==0x03e00008:
            step(i+1,live)
        elif op==3:
            carried=step(i+1,live)
            work.append((i+2,carried and 16<=reg<=23))
        elif op in (1,4,5,20,21) or (op==17 and rs==8):
            if op in (1,17):require(rt in (0,1),'conditional link or unsupported FP branch')
            to=i+1+((w&65535)^32768)-32768
            if op not in (5,21) or rs!=rt:
                work.append((to,step(i+1,live)))
            if op not in (4,20) or rs!=rt:
                work.append((i+2,live if op in (20,21) else step(i+1,live)))
        else:
            work.append((i+1,step(i,live)))
    require(uses==reached,'unreachable low consumer')

def repeated(pc,fn,symbols,require):
    if pc==RENDER_DEFAULT:return render_default(pc,fn,symbols,require)
    if pc==GE_DEFAULTS:return ge_defaults(pc,fn,symbols,require)
    name,size,groups=OWNERS[pc]
    require(fn.name==name and symbols.get(name)==pc and len(fn.body)==size,'high owner')
    words=struct.unpack('<%dI'%(size//4),fn.body)
    expected=[]
    shared=set()
    for symbol,hi,reg,consumers in groups:
        require(symbols.get(symbol)==ADDRESSES[symbol],'shared base target')
        require(1<=reg<=25 and not hi%4 and words[hi//4]==(15<<26|reg<<16),'upper register or addend')
        expected.append((hi,5,symbol))
        uses=set()
        for j,(offset,op,rt) in enumerate(consumers):
            require(offset>hi and not offset%4 and offset//4 not in uses,'consumer offset')
            require(op in (9,35,43,49) and words[offset//4]==(op<<26|reg<<21|rt<<16),'consumer encoding')
            uses.add(offset//4)
            expected.append((offset,6,symbol))
            if j:shared.add(offset)
        prove(words,hi//4,reg,uses,require)
    require(sorted(expected)==sorted(r for r in fn.relocs if r[1] in (5,6)),'shared symbol schedule')
    return shared

# Reviewed US display-list defaults. The function is straight-line and a0
# owns the geDisplay high half through the return delay slot. Its only GP
# reference is the byte clear. Generic owners still take the original decoder.
GE_DEFAULTS=0x08805630
OWNERS[GE_DEFAULTS]=('writeGeDefaults',1768,[])
def ge_defaults(pc,fn,symbols,require):
    import hashlib
    name,size,unused=OWNERS[GE_DEFAULTS]
    require(pc==GE_DEFAULTS and not unused and fn.name==name and symbols.get(name)==pc and
            len(fn.body)==size and symbols.get('geDisplay')==0x08bc7370 and
            symbols.get('geStateFlag')==0x08baab5c,'GE defaults owner')
    words=struct.unpack('<442I',fn.body)
    require(words[0]==0x3c040000 and words[-2]==0x03e00008,'GE defaults range')
    refs=[(0,5,'geDisplay')]
    lows=[]
    moves=0
    for j,w in enumerate(words[1:],1):
        byte=j*4
        op,rs,rt=w>>26,w>>21&31,w>>16&31
        if op in (35,43) and rs==4:
            require(rt in (5,6,7,8) and w&65535==0,'GE low effect or addend')
            lows.append((byte,op))
            refs.append((byte,6,'geDisplay'))
        elif op==40:
            require(byte==1732 and w==0xa3800000,'GE GP store')
            refs.append((byte,7,'geStateFlag'))
        elif op==43:
            require(rs in (5,6,7,8) and rt in (5,6,7,8) and not (w&65535),'GE command store')
        elif op==17 and rs==0:
            # mfc1 writes a GPR. Do not silently classify it as floating output.
            require(not (w&2047) and rt!=4,'GE high overwritten by mfc1')
            moves+=1
        elif w==0x03e00008:
            require(byte==1760,'GE early exit')
        else:
            require(op in (0,9,15,17) and dest(w,require)!=4,'GE high overwritten')
    require([op for off,op in lows]==[35,35,43]*61 and lows[-1][0]==1764 and moves==17,
            'GE cursor update count or return slot')
    require(tuple(refs)==fn.relocs and len(refs)==185,'GE ordered relocation inventory')
    require(hashlib.sha256(fn.body).hexdigest()=='e36540e1032071e6102650f3fbb63a46016361a61247c0e7c898e6fb5cc6bc91',
            'GE instruction drift')
    return {off for off,op in lows[1:]}

# US initializeRenderDefaults only. The first low builds &geDisplay in s2.
# The same s1 survives resetDisplayState, then feeds 59 cursor updates.
# No other owner, relocation type or ordinary HI/LO pair is relaxed.
RENDER_DEFAULT=0x08860c08
OWNERS[RENDER_DEFAULT]=('initializeRenderDefaults',2212,[])

def _render_reset_return(body,require):
    """Check all control transfers and the nonvolatile save area of the pinned callee."""
    import hashlib
    require(len(body)==5612,'render reset extent')
    code=struct.unpack('<1403I',body)
    require(code[:7]==(0x27bdffa0,0xafb00040,0x00808025,0xafb10044,0xafb20048,0xafb3004c,0xafbf0050)
            and code[-7:]==(0x8fb00040,0x8fb10044,0x8fb20048,0x8fb3004c,0x8fbf0050,0x03e00008,0x27bd0060),
            'render reset saved GPRs or return slot')
    # The first call fills the lower 64 bytes. The other five call sites
    # pass this matrix as a read-only input. The first save is at sp+64.
    require(code[8:10]==(0x03a02025,0x34060040),'render reset scratch extent')
    calls=[]
    for i in range(7,len(code)-7):
        w=code[i]
        op,rs,rt=w>>26,w>>21&31,w>>16&31
        if op==3:
            calls.append((4*i,0x08804000+4*(w&0x3ffffff),code[i+1]))
        elif op==5:
            require(i*4==4756 and w==0x14a0fff3 and code[i+1]==0x8e040000,
                    'render reset loop or slot')
        else:
            # dest rejects indirect transfers, early returns, further branches
            # and effects outside the integer and COP1 subset in this callee.
            target=rt if op==17 and rs==0 else dest(w,require)
            require(target!=29 and not (op==43 and rs==29),'render reset save-area lifetime')
    require(calls==[(40,0x089645dc,0x24a58000),(4564,0x088e00a8,0x03a02825)]+
            [(j,0x088e0004,0x03a03025) for j in (4604,4644,4684,4736)],'render reset call or slot')
    require(hashlib.sha256(body).hexdigest()=='5ee0969b11a53cba697fb4fdf96cd5b18d6c81264e4824f37d9de4343b6b6989',
            'render reset instruction drift')

def render_default(pc,fn,symbols,require):
    import hashlib
    require(pc==RENDER_DEFAULT and fn.name=='initializeRenderDefaults' and symbols.get(fn.name)==pc
            and fn.section=='.text' and len(fn.body)==2212,'render defaults owner')
    addresses={
        'sceneHeap':0x08bc7230,'geDisplay':0x08bc7370,'geStateFlag':0x08baab5c,
        'useViewMode':0x08a069dc,'beginViewBuffer':0x08a06d3c,'resetDisplayState':0x088e02c8,
        'clearBuffers':0x088dfe80,'swapViewBuffer':0x08a06fe0,'syncImages':0x08a07508,
        'reserveObject':0x08abe278,'growDisplayListeners':0x0886097c,'freeObject':0x08abe2c0,
        'baseListenerMethods':0x08ba92c4,'displayListenerMethods':0x08ba92e4,'onDisplayEvent':0x08b21284}
    require(all(symbols.get(k)==v for k,v in addresses.items()),'render defaults symbol address')
    words=struct.unpack('<553I',fn.body)
    refs=[]
    for j,key in ((52,'useViewMode'),(84,'useViewMode'),(92,'beginViewBuffer'),(108,'resetDisplayState'),
                  (1900,'clearBuffers'),(1908,'swapViewBuffer'),(1916,'syncImages'),(1928,'reserveObject'),
                  (2096,'growDisplayListeners'),(2176,'freeObject')):
        require(words[j//4]==0x0c000000,'render defaults call or addend')
        refs.append((j,4,key))
    for high,low,key,reg,out in ((8,32,'sceneHeap',16,16),(100,104,'geDisplay',17,18),
                                 (1944,1948,'baseListenerMethods',5,5),(1956,1964,'displayListenerMethods',5,5),
                                 (1972,1976,'onDisplayEvent',5,5)):
        require(words[high//4]==(0x3c000000|reg<<16) and words[low//4]==(0x24000000|reg<<21|out<<16),
                'render defaults pair or addend')
        refs.extend(((high,5,key),(low,6,key)))
    # Branch at +28 to +68, else +60 to +92. Both arms call useViewMode,
    # converge before the producer, and execute +104 before the reset call.
    require(words[7]==0x10800009 and words[15:17]==(0x10000007,0) and
            words[14]==words[22]==0x34080200 and words[24]==0 and words[28]==0x02402025,
            'render defaults path or delay slot')
    # The confirmed reset return is +116. No control transfer is allowed
    # between this point and the final low. Track mfc1 as a GPR write.
    lows=[]
    moves=commands=0
    fp={640:0xe64c0010,964:0xe7ad0004,980:0xe7ad0008,988:0xc7ac0004,
        1024:0xe7ad000c,1036:0xc7ad0008,1076:0xc7ae000c}
    for j in range(116,1888,4):
        w=words[j//4]
        op,rs,rt=w>>26,w>>21&31,w>>16&31
        if op in (35,43) and rs==17:
            require(rt in (4,5,6,7) and not (w&65535),'render cursor operand or addend')
            lows.append((j,op))
            refs.append((j,6,'geDisplay'))
        elif op==43:
            require((rs,rt) in ((4,5),(4,6),(6,4),(7,4)) and not (w&65535),'render command store')
            commands+=1
        elif op==40:
            require(j==848 and w==0xa3800000,'render GP store or addend')
            refs.append((j,7,'geStateFlag'))
        elif op in (49,57):
            require(fp.get(j)==w,'render floating memory access')
        elif op==17 and rs==0:
            require(rt in (4,6) and not (w&2047),'render mfc1 clobber')
            moves+=1
        else:
            require((op==0 and w&63 in (2,37)) or op in (9,13,15) or
                    (op==17 and rs==4 and not (w&2047)) or (j==584 and w==0x460d6300),
                    'render straight-line lifetime')
            require(dest(w,require) not in (17,18,28,29),'render base or frame clobber')
    require([op for j,op in lows]==[35,35,43]*59 and lows[0][0]==116 and lows[-1][0]==1884
            and moves==15 and commands==59,'render cursor coverage')
    require(words[472]==0x02402025 and words[476]==0x00004825 and words[481]==0x34110000,
            'render last cursor use or s1 kill')
    require(words[535:537]==(0x00e0f809,0x02262021) and words[-2:]==(0x03e00008,0x27bd0030),
            'render dispatch or return slot')
    require(len(refs)==198 and tuple(sorted(refs))==fn.relocs,'render ordered relocation inventory')
    require(hashlib.sha256(fn.body).hexdigest()=='0d966624db92f7012e0451464742858222a9f87e7984c4fce3d79c7a8da347c2',
            'render defaults instruction drift')
    # Read the same pinned retail input as the ordinary binder. The direct
    # JAL, callee identity and its return path are all required here.
    from reference import Reference,BASE
    ref=Reference()
    offset=addresses['resetDisplayState']-BASE
    require(BASE==0x08804000 and ref.gp+BASE==0x08bb1d60 and
            struct.unpack_from('<I',ref.text,pc-BASE+848)[0]==0xa3808dfc and
            struct.unpack_from('<I',ref.text,pc-BASE+108)[0]==(0x0c000000|offset//4),
            'render GP displacement or reset destination')
    _render_reset_return(ref.text[offset:offset+5612],require)
    return {j for j,op in lows}
