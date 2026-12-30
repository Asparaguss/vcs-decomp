"""Pinned compiler and relocatable ELF objects for the VCS clean project."""
from reference import *
import subprocess, tarfile, tempfile, os
from collections import defaultdict
from bisect import bisect_left

SNC=WORK/'work/tools/pspsnc-1.2.7503'
CLI=WORK/'work/tools/objdiff-3.8.3/objdiff-cli.exe'
ZIG=WORK/'work/vcs/zig-windows-x86_64-0.13.0/zig.exe'
PINS={'snc':'0d10a4b387e45b62369eea21b6693fc5517335033bf65e65aa7b543a916f4d6d',
      'objdiff':'dd12dfb5e9e94a7f6c949a37e1815963cf2cffe4c87b4999b7ebc8c15b398a1f',
      'zig':'2e44af5bbf7a72ef8cbdae370284687c95d65a19affa469d2ad0364d905b8e84'}
PROFILES={'O2':['-O2'],'debug':['-O2','-g'],'gp':['-O2','-g','-G8'],
          'gp16_sched0':["-O2","-g","-G16","-Xsched=0"],
          'stream_constp1':["-O2","-g","-G8","-Xsched=1","-Xconstp=1"],
          'gp_alias1':["-O2","-g","-G8","-Xalias=1"],
          'gp_mopt2':["-O2","-g","-G8","-Xmopt=2"],
          'gp_mopt1':["-O2","-g","-G8","-Xmopt=1","-Xfcm=0"],
          'gp_alias0':["-O2","-g","-G8","-Xalias=0"],
          'gp_copyp1':["-O2","-g","-G8","-Xcopyp=1"],
          'mo_nosourcedebug1':["-O2","-g","-G8","-Xnosourcedebug=1","-Xmopt=2"],
          'ns_sched1':["-O2","-g","-G8","-Xsched=1","-Xnosourcedebug=1"],
          'gp_nosourcedebug1':["-O2","-g","-G8","-Xnosourcedebug=1"],
          'gp16':["-O2","-g","-G16"],
          'gp_nog':["-O2","-G8"],
          'gp_constp0':["-O2","-g","-G8","-Xconstp=0"],
          'gp_unscheduled':["-O2","-g","-G8","-Xsched=0"],
          'mopt2':["-O2","-g","-Xmopt=2"],
          'stream16':["-O2","-g","-G16","-Xsched=1"],
          'stream':['-O2','-g','-G8','-Xsched=1'],
          'stream_alias':['-O2','-g','-G8','-Xsched=1','-Xalias=0'],
          'gp_fcm':['-O2','-g','-G8','-Xfcm=2'],'gp3':['-O3','-g','-G8'],
          'unscheduled':['-O2','-Xsched=0'],'unscheduled_debug':['-O2','-Xsched=0','-g'],
          'single':['-O2','-Xretpts=1'],'single_debug':['-O2','-Xretpts=1','-g']}
def check_tools():
    arc=SNC/'compiler.tar.gz'
    assert filehash(arc)==PINS['snc'] and filehash(CLI)==PINS['objdiff'] and filehash(ZIG)==PINS['zig']
    versions={}
    with tarfile.open(arc) as f:
        for path in SNC.iterdir():
            if path.suffix.lower() in ('.exe','.dll'):
                local=path.read_bytes()
                assert f.extractfile(path.name).read()==local
                versions[path.name]=sha(local)
    assert 'pspsnc.exe' in versions
    return dict(PINS,binaries=versions)

def execute(argv,cwd,timeout=90,temporary=None):
    # The legacy assembler fails if the temporary pathname is long.
    env=dict(os.environ,TMP=str(temporary or cwd),TEMP=str(temporary or cwd),ZIG_GLOBAL_CACHE_DIR=str(cwd/'zig-cache'))
    p=subprocess.run(argv,cwd=cwd,env=env,stdin=subprocess.DEVNULL,capture_output=True,timeout=timeout,
                      creationflags=subprocess.CREATE_NO_WINDOW)
    if p.returncode:
        raise RuntimeError([str(x) for x in argv],p.returncode,(p.stderr+p.stdout).decode('utf-8','replace')[:2400])
    return p.stdout+p.stderr

def check_diagnostic(path,profile,msg):
    """Keep warnings fatal except for one exactly identified, exhaustively checked path."""
    if not msg:return
    expected=ROOT/'src/level_facing/facing.cpp'
    assert path==expected and profile=='gp',msg
    assert filehash(expected)=='bf4f32987d85f213bbd2a5ec45a2337567d39607fb2d93d59e33952c1d851fc4',msg
    assert filehash(ROOT/'src/level_draw/part_view.hpp')=='fe95792a9f7f9d5a689dd18594b1495e80e56c703b3cd7e26f72bd1e649b3666',msg
    assert msg==str(expected).encode('ascii')+b'(24): warning: potential uninitialized reference to "extra" in func "partFacing"\r\n',msg
    # Only bits 9 and 10 determine whether extra is read or written. Higher bits
    # cannot change this implication. 0x200 has priority if both bits are set.
    for flags in range(0x800):
        if flags&0x600:assert flags&0x200 or flags&0x400

def compile_unit(path,profile):
    path=path.resolve()
    assert path.is_relative_to(ROOT/'src') and path.suffix in ('.cpp','.c')
    with tempfile.TemporaryDirectory(dir=WORK/'tmp',prefix='cl') as d:
        wd=Path(d)
        msg=execute([SNC/'pspsnc.exe',*PROFILES[profile],'-c',path,'-o',wd/'unit.o'],WORK,temporary=wd)
        check_diagnostic(path,profile,msg)
        data=(wd/'unit.o').read_bytes()
        assert word(data,36)==0x10a23001
        return data

def canonical_debug_copy(data):
    """Keep the original object. Normalize just the observed four-byte build
    time of an unallocated SNC debug section in a separate audit copy."""
    meta=Elf(data)
    if '.debug_srcinfo' not in meta.names:return data
    sec=meta.names['.debug_srcinfo']
    raw=bytearray(data)
    assert sec.flags==0 and sec.size>=36 and raw[sec.offset:sec.offset+12]==bytes(12)
    assert 1704067200<=word(raw,sec.offset+16)<4102444800
    struct.pack_into('<I',raw,sec.offset+16,0)
    assert Elf(bytes(raw)).functions()==meta.functions()
    return bytes(raw)

@dataclass(frozen=True)
class Symbol:
    name:str
    offset:int
    length:int
    kind:int
    section:int

@dataclass(frozen=True)
class Function:
    name:str
    body:bytes
    relocs:tuple
    section:str
    offset:int

class Elf:
    def __init__(self,data):
        self.raw=data
        self.sections=parse(data)
        self.names={s.name:s for s in self.sections}
        self.symbols=[]
        if '.symtab' in self.names:
            names=self.section(self.sections[self.names['.symtab'].link])
            for i,offset,length,kind,_,idx in struct.iter_unpack('<IIIBBH',self.section('.symtab')):
                self.symbols.append(Symbol(ztext(names,i),offset,length,kind,idx))
    def section(self,sec):
        if isinstance(sec,str): sec=self.names[sec]
        return self.raw[sec.offset:sec.offset+sec.size]
    def functions(self):
        rel=defaultdict(list)
        for s in self.sections:
            if s.kind!=9 or not self.sections[s.info].executable:continue
            assert s.link==self.names['.symtab'].index and s.entry==8
            for site,ident in struct.iter_unpack('<II',self.section(s)):
                sym=self.symbols[ident>>8]
                rel[s.info].append((site,ident&255,sym.name))
        # Index ranges once. The original REL order (including out-of-order
        # HI/LO records) is significant and must survive the lookup.
        index={sec:sorted((site,i) for i,(site,_,_) in enumerate(rows))
               for sec,rows in rel.items()}
        result={}
        for sym in self.symbols:
            if sym.kind not in (2,18) or not sym.length or sym.section>=len(self.sections):continue
            sec=self.sections[sym.section]
            if not sec.executable:continue
            start=sym.offset
            end=start+sym.length
            assert (start|end)%4==0 and end<=sec.size and sym.name not in result,(sec.name,sym)
            sites=index.get(sym.section,())
            positions=sites[bisect_left(sites,(start,)):bisect_left(sites,(end,))]
            entries=(rel[sym.section][i] for i in sorted(i for _,i in positions))
            refs=tuple((a-start,k,d) for a,k,d in entries)
            assert all(i%4==0 for i,_,_ in refs) and len({i for i,_,_ in refs})==len(refs)
            body=self.raw[sec.offset+start:sec.offset+end]
            result[sym.name]=Function(sym.name,body,refs,sec.name,start)
        return result

def signed16(x):
    return ((x&65535)^32768)-32768

class Reject(ValueError): pass
def require(cond,why):
    if not cond: raise Reject(why)

# The two loads of the 64-bit seek start use opposite words in the same
# GP-relative object. Permit its high word only at the reviewed load.
import relocation_flow
import display_index
import light_fields
GP_FIELDS={(0x08809cd4,'archiveStart'):4,
           (0x08890860,'previousCameraTime'):4,(0x0889087c,'previousCameraTime'):4,
           (0x0881e09c,'weaponBit'):4,(0x0881e0c0,'weaponFilter'):4}
GP_FIELDS.update({(pc+off,'immediateShift'):lane for pc,sites in relocation_flow.SHIFT.items()
                  for off,op,rt,lane in sites if lane})
GP_FIELDS.update(display_index.FIELDS)
GP_FIELDS.update(light_fields.ADDENDS)

def camera_clock(ref,fn,symbols):
    """Nonzero GP offsets from the upper half of the single 64-bit camera clock."""
    at=0x08890838
    require(len(fn.body)==156 and fn.name=='showCameraBuffer' and symbols.get(fn.name)==at,'camera buffer owner')
    s=ref.byname['.sbss']
    stamp=symbols.get('previousCameraTime')
    require(stamp==0x08bb34e0 and stamp-BASE-s.addr==0x60 and s.size>=0x68 and s.kind==8,'camera clock layout')
    expected=[(40,35,5,4),(44,35,4,0),(68,43,3,4),(76,43,2,0)]
    require([(i,k) for i,k,n in fn.relocs if n=='previousCameraTime']==[(i,7) for i,_,_,_ in expected],
            'camera clock order')
    for i,op,r,field in expected:
        require(word(fn.body,i)==(op<<26|28<<21|r<<16|field) and at-BASE+i not in ref.fixes,
                'camera clock register, addend or fixup')
    require([word(fn.body,i) for i in (52,56,64,72)]==[0x0044382b,0x00654023,0x01072823,0x00442023],
            'camera clock subtraction with borrow')

def mask_words(ref,fn,symbols):
    """Two high/low pairs around the 64-bit shift at 0881e0b8."""
    rels=((8,7,'weaponBit'),(12,7,'weaponBit'),(36,4,'__ashldi3'),
          (44,7,'weaponFilter'),(48,7,'weaponFilter'))
    require(len(fn.body)==80 and fn.relocs==rels,'mask load order')
    names={'weaponBit':0x08baa5d8,'weaponFilter':0x08baa5e0,'__ashldi3':0x08b60e84}
    require(all(symbols.get(k)==v for k,v in names.items()),'mask addresses')
    pos=names['weaponBit']-BASE-ref.byname['.sdata'].addr
    require(pos>=0 and struct.unpack_from('<QQ',ref.data('.sdata'),pos)==(1,0xfff),'mask initial values')
    for (site,kind,name),rt in zip(rels,(7,6,0,5,4)):
        if kind==7:
            require(word(fn.body,site)>>16 == (35<<10 | 28<<5 | rt),'mask GP load width or register')
    # Move the first pair to a1:a0. Combine the two words of the AND result.
    for off,ops in [(24,[0x00e02825,0x00c02025]),(36,[0x0c000000,0x01003025]),
                    (52,[0x00652824,0x00442024,0x00a41025,0x0002102b])]:
        require(all(word(fn.body,off+4*j)==v for j,v in enumerate(ops)),'mask consumer')

# The stock script collector stages arguments in a single array. SNC keeps
# the unadjusted upper half live in a callee-saved register through a call,
# using it once for the pointer and once for the first element. Reject all
# other extra lows until their separate definitions and lifetimes are proved.
ARGUMENTS=0x08bc7408
SCRIPT_NAMES=('scriptParameters','scriptParameters_08bc7408')

def script_lifetime(code,hi,first,last):
    require(0<=hi<first<last<len(code) and not (hi|first|last)&3,'shared positions')
    h=word(code,hi)
    r=h>>16&31
    require(h>>21==15<<5 and 16<=r<=23,'shared upper register')
    for offset,op in ((first,9),(last,35)):
        w=word(code,offset)
        require(w>>26==op and w>>21&31==r,'shared low register')
    # A branch into the middle or a second definition invalidates the proof.
    # Include delay slots and preamble. A later branch may not reenter it.
    for i in range(0,len(code),4):
        w=word(code,i);k=w>>26
        if i>last:
            if k in (1,4,5,6,7,20,21,22,23) or k==17 and (w>>21&31)==8:
                require(i+4+4*signed16(w)>last,'shared backward branch')
            require(k!=2 and not(k==0 and w&63 in (8,9) and w!=0x03e00008),'shared tail')
            continue
        if i in (hi,last):continue
        if k in (3,43):continue # jal preserves s0..s7, sw has no destination
        if k in (9,13,35,15):dest=w>>16&31
        elif k==0 and (w==0 or w&63 in (33,37)):dest=w>>11&31
        else:raise Reject('shared flow or unknown operation')
        require(i<hi or dest!=r,'shared clobber')
    return r

def shared_script(fn,symbols):
    counts=Counter((k,n) for i,k,n in fn.relocs if k in (5,6))
    extra=[n for k,n in counts if k==6 and counts[k,n]>counts[5,n]]
    if not extra:return None
    require(len(extra)==1 and extra[0] in SCRIPT_NAMES,'unreviewed shared low')
    name=extra[0]
    require(symbols.get(name)==ARGUMENTS,'shared script destination')
    sites=[(i,k) for i,k,n in fn.relocs if n==name]
    require([k for i,k in sites]==[5,6,6] and sum(counts.values())==3,'shared record order')
    hi,a,b=[i for i,k in sites]
    script_lifetime(fn.body,hi,a,b)
    return b

# These handlers allocate the label bank and handle null keys before defining
# the saved script array base. Each reviewed branch rejoins before that LUI.
# Entry -> (source name, length, argument count, last low site, call target).
LABEL_CALLS={
    0x08aeeff0:('scriptBig',236,2,180,0x08ab9448),
    0x08aef0dc:('scriptPrint',232,2,176,0x08ab8f3c),
    0x08aef1c4:('scriptPriority',240,2,176,0x08ab9068),
    0x08aef2b4:('scriptSoon',232,2,176,0x08ab9160),
    0x08aef3bc:('scriptBigNumber',264,3,188,0x08aba104),
    0x08aef4c4:('scriptPrintOne',260,3,184,0x08ab9c74),
    0x08aef5c8:('scriptPriorityOne',268,3,184,0x08ab9de8),
    0x08aef6d4:('scriptSoonOne',260,3,184,0x08ab9f28),
    0x08aef7d8:('scriptQueueBig',236,2,180,0x08ab953c),
    0x08aef8c4:('scriptQueueBigOne',264,3,188,0x08aba21c),
    0x08aefa3c:('scriptPrintTwo',260,4,184,0x08ab9c74),
    0x08aefb40:('scriptPriorityTwo',268,4,184,0x08ab9de8),
    0x08aefc4c:('scriptSoonTwo',260,4,184,0x08ab9f28),
    0x08aefd50:('scriptPrintThree',260,5,184,0x08ab9c74),
    0x08aefe54:('scriptPriorityThree',268,5,184,0x08ab9de8),
    0x08aeff60:('scriptPrintFour',260,6,184,0x08ab9c74),
    0x08af0064:('scriptPrintSix',260,8,184,0x08ab9c74),
}

def label_lows(pc,fn,symbols):
    name,size,argc,last,post=LABEL_CALLS[pc]
    require(fn.name==name and len(fn.body)==size,'label owner')
    array='scriptParameters_08bc7408'
    dispatch=f'postLabel_{post:08x}'
    collector='collectParameters_0886589c'
    targets={'labelService':0x08baf748,'reserveObject_08abe278':0x08abe278,
             'initLabelService':0x089f620c,collector:0x0886589c,'scriptBuffer':0x08baab84,
             'resolveLabel':0x089f6390,array:ARGUMENTS,dispatch:post}
    require(all(symbols.get(k)==v for k,v in targets.items()),'label identity')
    expected=((4,7,'labelService'),(48,4,'reserveObject_08abe278'),(68,4,'initLabelService'),
              (80,7,'labelService'),(84,7,'labelService'),(100,4,collector),(116,7,'scriptBuffer'),
              (136,4,'resolveLabel'),(144,5,array),(148,6,array),(168,4,collector),
              (last,6,array),(size-44,4,dispatch))
    require(fn.relocs==expected,'label records')
    # The branch-likely at 112 conditionally executes the GP load at 116.
    branches={36:(5,5,84),60:(4,18,80),112:(21,4,128),120:(4,0,132)}
    for site in range(0,144,4):
        w=word(fn.body,site);op=w>>26
        if site in branches:
            require((op,w>>21&31,site+4+4*signed16(w))==branches[site] and
                    (w>>16&31)==0,'label branch or delay')
        elif site in (48,68,100,136):require(w==3<<26,'label call')
        else:require(op in (9,13,35,43) or op==0 and (w==0 or w&63 in (33,37)),'label control flow')
    require(word(fn.body,144)==0x3c130000 and word(fn.body,148)==0x26740000
            and word(fn.body,164)==0x34060000+argc and word(fn.body,168)==3<<26
            and word(fn.body,172)==0x02803825 and word(fn.body,last)==(0x8e650000 if argc==2 else 0x8e670000),
            'label collector or uses')
    require(script_lifetime(fn.body[144:],0,4,last-144)==19,'label saved register')
    return (last,)

def grid_lows(pc,fn,symbols):
    """Two radar display-list passes share one saved GE cursor base.
    Restrict the proof to this owner, all known uses and the complete CFG.
    """
    require(pc==0x088178a0 and fn.name=='buildGridLists' and len(fn.body)==504,
            'GE list owner')
    defs={'geDisplay':0x08bc7370,'sceneHeap':0x08bc7230,'activateSceneHeap':0x089b9abc,
          'allocateImage':0x08abe57c,'copyList':0x089645dc,'openCursor':0x088df9d0}
    require(all(symbols.get(k)==v for k,v in defs.items()),'GE list symbol targets')
    loads={0x90:5,0xa0:4,0xc8:4,0xdc:4,0x100:4,0x124:4,0x13c:6}
    stores={0xb0:4,0xd4:4,0xe4:4,0x118:4,0x12c:4,0x14c:5}
    uses={**loads,**stores}
    calls={0x7c:'activateSceneHeap',0x15c:'allocateImage',0x170:'copyList',0x188:'openCursor'}
    records=[(0x48,5,'sceneHeap'),(0x60,6,'sceneHeap'),(0x4c,5,'geDisplay'),(0x64,6,'geDisplay')]
    records+=sorted([(i,6,'geDisplay') for i in uses]+[(i,4,n) for i,n in calls.items()])
    require(tuple(records)==fn.relocs,'GE list record order')
    code=fn.body
    for i,op in {0x10:0xafb10024,0x48:0x3c100000,0x4c:0x3c110000,0x60:0x26100000,
                 0x64:0x263e0000,0x1cc:0x8fb10024}.items():
        require(word(code,i)==op,'GE register save, definition or restore')
    for i,reg in uses.items():
        op=35 if i in loads else 43
        require(word(code,i)==(op<<26|17<<21|reg<<16),'GE pointer load or store')
    # Both backedges return after the high definition. Every direct call uses
    # the standard nonvolatile s1 convention. No likely branch may annul a slot.
    branches={0x70:(5,4,0x90),0x88:(4,4,0x7c),0xac:(4,22,0xe8),
              0xe8:(4,18,0x130),0x1c0:(5,4,0x6c)}
    delays={0x70:0,0x7c:0x2825,0x88:0x02002025,0xac:0xae240000,0xe8:0x00123a02,
            0x15c:0x02002025,0x170:0x8fa5001c,0x188:0x34060004,0x1c0:0x26940004,0x1f0:0x27bd0050}
    for i,slot in delays.items():require(word(code,i+4)==slot,'GE delay slot')
    for i in range(0,len(code),4):
        w=word(code,i);op=w>>26
        if i in branches:
            require((op,w>>21&31,i+4+4*signed16(w))==branches[i] and not w>>16&31,
                    'GE control flow')
        elif i in calls:require(w==0x0c000000,'GE JAL')
        elif i==0x1f0:require(w==0x03e00008,'GE return')
        elif op==43:continue
        else:
            require(op in (9,10,13,15,35,36) or (op==0 and w&63 in (0,2,33,35,36,37)),
                    'GE unknown instruction')
            dst=(w>>(16 if op else 11))&31
            require(dst!=17 or i in (0x4c,0x1cc),'GE saved register clobber')
    return frozenset(uses)

def area_name_index(fn,symbols):
    """Prove the indexed GPREL16 word in the call's delay slot.

    The GP displacement denotes the start of the four-entry table.
    The index register is formed from the active area, scaled by a pointer.
    All other GPREL16 loads still have to use gp directly.
    """
    require(len(fn.body)==388,'area transition size')
    expected=((0xd4,7,'collisionArea'),(0xe0,4,'displayArea'),(0xe4,7,'areaNames'))
    require(tuple(t for t in fn.relocs if 0xd4<=t[0]<=0xe4)==expected,'area name relocations')
    for key,value in [('collisionArea',0x08bb3b44),('displayArea',0x08935aa4),
                      ('areaNames',0x08bb1b54)]:
        require(symbols.get(key)==value,'area index owner')
    steps=(0x8f840000,0x00042080,0x03842021,0x0c000000,0x8c840000)
    require(tuple(word(fn.body,i) for i in range(0xd4,0xe8,4))==steps,'area name lookup')
    return 0xe4

def alpha_cursor_lows(pc,fn,symbols):
    """The alpha wrapper saves s0 across exactly one non-tail draw call."""
    require(pc==0x0894628c and fn.name=='drawAlphaLevel' and len(fn.body)==92,'alpha cursor owner')
    require(symbols.get('geDisplay')==0x08bc7370 and symbols.get('drawDefaultLevel')==0x0895bba4,
            'alpha symbol')
    uses={0x14:(35,6),0x1c:(35,5),0x2c:(43,5),0x30:(35,4),0x40:(35,4),0x48:(43,4)}
    refs=[(0x10,5,'geDisplay'),(0x28,4,'drawDefaultLevel')]
    refs.extend((pos,6,'geDisplay') for pos in uses)
    require(fn.relocs==tuple(sorted(refs)),'alpha cursor binding order')
    for pos,(op,reg) in uses.items():
        w=word(fn.body,pos)
        require((w>>26,w>>21&31,w>>16&31,w&65535)==(op,16,reg,0),'alpha cursor access')
    # s0 is defined once, preserved by the normal PSP call ABI and restored
    # after the final cursor update. The first store runs in the JAL delay slot.
    for pos,target in ((8,0xafb00000),(16,0x3c100000),(32,0xafbf0004),(40,3<<26),
                       (76,0x8fb00000),(80,0x8fbf0004),(84,0x03e00008),(88,0x27bd0010)):
        require(word(fn.body,pos)==target,'alpha register or call')
    for pos in range(0,len(fn.body),4):
        if pos in uses or pos in (8,16,32,40,76,80,84,88):continue
        w=word(fn.body,pos)
        op,src,dst=w>>26,w>>21&31,w>>16&31
        require(op in (9,15,43) or (op==0 and w&63==37 and w>>11&31!=16),
                'alpha flow or destination')
        require(16 not in (src,dst),'extra alpha cursor user')
    return tuple(i for i in uses if i!=0x14)

# Exact shared-high cases in the three four-corner builders. Each lower use has
# a different role: pointer construction followed by a direct U-coordinate store.
SPRITE_BUFFER={
    0x08af47c0:('setBoxVertices',500,0x88,0x8c,0xc8,10,11,3,((0x4c,16),(0x50,17),(0x78,16))),
    0x08af49b4:('setQuadVertices',444,4,0x10,0x58,10,11,8,((0xc,0),)),
    0x08af4b70:('setUvVertices',500,0x4c,0x6c,0xa4,11,9,3,((0x1c,4),(0x20,5),(0x40,7)))
}

def sprite_buffer_low(pc,fn,symbols):
    owner,size,hi,add,store,reg,pointer,u,loads=SPRITE_BUFFER[pc]
    require(fn.name==owner and len(fn.body)==size and symbols.get(owner)==pc,'sprite entry')
    require(symbols.get('radarVertexBuffer')==0x08bddfb0,'unknown vertex buffer')
    gps=(('screenScaleX',0x08bb1f20),('screenScaleY',0x08bb1f24),('spriteDepth',0x08bb45dc))
    expected=[]
    for (pos,f),(name,addr) in zip(loads,gps[-len(loads):]):
        require(symbols.get(name)==addr and word(fn.body,pos)==(49<<26|28<<21|f<<16),'vertex scale or depth')
        expected.append((pos,7,name))
    expected.extend((i,t,'radarVertexBuffer') for i,t in [(hi,5),(add,6),(store,6)])
    require(fn.relocs==tuple(expected),'sprite relocation count, name or order')
    require(word(fn.body,hi)==(15<<26|reg<<16) and word(fn.body,add)==(9<<26|reg<<21|pointer<<16)
            and word(fn.body,store)==(41<<26|reg<<21|u<<16),'sprite HI16 and both LO16 operands')
    # Prove straight-line reachability and no GPR definition killing the LUI value.
    for i in range(hi+4,store,4):
        w=word(fn.body,i)
        op,src,dst=w>>26,(w>>21)&31,(w>>16)&31
        if op==0 and w&63 in (0,3):write=(w>>11)&31
        elif op==17 and src in (0,4,16):write=dst if src==0 else None
        elif op==15 or op==9 and i==add:write=dst
        elif op in (41,49):write=None
        else:raise Reject('unexpected vertex register flow')
        require(write!=reg,'clobbered vertex base')
    return (store,)

def bind(ref,pc,fn,symbols,base=None):
    """Build the PRX bytes for a single source body from declared symbols.
    No operand bits are copied from stock. Reject unsupported addends.
    An optional base instead constructs the runtime form for a second check.
    """
    assert BASE<=pc<BASE+len(ref.text)
    start=pc-BASE
    code=bytearray(fn.body)
    if pc==0x0881e094:mask_words(ref,fn,symbols)
    if pc==0x08890838:camera_clock(ref,fn,symbols)
    expected={i-start:ref.fixes[i] for i in range(start,start+len(code),4) if i in ref.fixes}
    indexed=area_name_index(fn,symbols) if pc==0x08ad6158 else None
    display_bases=display_index.bases(ref,pc,fn,symbols,require)
    light_fields.check(pc,fn,symbols,require)
    lanes=relocation_flow.shift_lanes(pc,fn,symbols,require)
    used={}
    pairs=Counter()
    if pc==0x088178a0:
        shared=grid_lows(pc,fn,symbols)
    elif pc==0x0894628c:
        shared=alpha_cursor_lows(pc,fn,symbols)
    elif pc in SPRITE_BUFFER:
        shared=sprite_buffer_low(pc,fn,symbols)
    elif pc in LABEL_CALLS:
        shared=label_lows(pc,fn,symbols)
    elif pc in relocation_flow.OWNERS:
        shared=relocation_flow.repeated(pc,fn,symbols,require)
    else:
        tail=shared_script(fn,symbols)
        shared=() if tail is None else (tail,)
    position=-1
    for i,kind,name in fn.relocs:
        require(name in symbols and name!='','unbound symbol '+name)
        absaddr=symbols[name]
        rva=absaddr-BASE
        seg=int(rva>=ref.segments[1][2])
        disp=rva-ref.segments[seg][2]
        require(0<=disp<ref.segments[seg][5],f'bad target {name}')
        op=word(code,i)
        require(i not in used,'duplicate relocation')
        if kind==7:
            # Standard MIPS GPREL16 is consumed by the linker. The stock
            # module has no relocation for this signed GP displacement.
            require(i not in expected and op>>21&31==display_bases.get(i,4 if i==indexed else 28),
                    'unresolved GP reference')
            addend=GP_FIELDS.get((pc+i,name),0)
            if name=='immediateShift':require(lanes.get(i)==addend,'shift field owner')
            if name in ('weaponBit','weaponFilter') and addend:
                require(pc==0x0881e094,'mask owner')
            require(signed16(op)==addend,'GP addend')
            absaddr+=addend
            rva+=addend
            value=rva-ref.gp
            require(-32768<=value<=32767,'GP range')
            require((word(ref.text,start+i)&65535)==(value&65535),'wrong GP target')
            result=(op&0xffff0000)|(value&65535)
        else:
            require(expected.pop(i,None)==(seg<<16)|kind,'relocation site, kind or segment')
            # Within a function, preserve the original REL sequence as well
            # as the set of sites. GP records were consumed before PRX output.
            require(ref.ordinal[start+i]>position,'PRX record order')
            position=ref.ordinal[start+i]
            address=disp if base is None else base+rva
            if kind==4:
                require((op>>26) in (2,3) and not op&0x3ffffff and not address&3,'jump shape')
                require((word(ref.text,start+i)&0x3ffffff)*4==disp,'jump target')
                result=op|((address>>2)&0x3ffffff)
            elif kind in (5,6):
                require(not op&65535,'nonzero HI/LO addend')
                if kind==5:
                    require(op>>26==15,'bad HI16 opcode')
                    pairs[name]+=1
                else:
                    require(op>>26 in (8,9,32,33,35,36,37,40,41,43,49,57),'bad LO16 opcode')
                    if i not in shared:
                        require(pairs[name]>0,'bad LO16 pair')
                        pairs[name]-=1
                field=((disp+32768)>>16 if kind==5 else disp)&65535
                require(word(ref.text,start+i)&65535==field,'HI/LO target')
                result=(op&0xffff0000)|(((address+32768)>>16 if kind==5 else address)&65535)
            elif kind==2:
                require(op==0 and word(ref.text,start+i)==disp,'absolute target')
                result=address
            else:
                raise Reject('unhandled relocation '+str(kind))
        struct.pack_into('<I',code,i,result)
        used[i]=(kind,name,absaddr)
    require(not expected and not any(pairs.values()),'stock relocation or low half absent')
    return bytes(code),used

def compare(ref,record,fn,symbols):
    pc=record['pc']
    result=dict(pc=f'{pc:08x}',name=fn.name,stock=record['bytes'],compiled=len(fn.body),
        compiled_sha256=sha(fn.body),relocations=fn.relocs,exact=False,object_identical=False,
        text_identical=False,reason='')
    if not record['linear'] or record['section']!='.text':
        result['reason']='uncertain extent or import'
        return result
    expected=ref.text[pc-BASE:pc-BASE+record['bytes']]
    result['stock_sha256']=sha(expected)
    result['text_identical']=fn.body==expected
    if len(fn.body)!=len(expected):
        result['reason']='length'
        return result
    try:
        assembled,refs=bind(ref,pc,fn,symbols)
    except Reject as err:
        result['reason']=str(err)
        return result
    result.update(bound_sha256=sha(assembled),targets=refs)
    if assembled!=expected:
        result.update(reason='instruction bytes',first_difference=next(i for i,(l,r) in enumerate(zip(assembled,expected)) if l!=r))
        return result
    result.update(exact=True,object_identical=(not fn.relocs and result['text_identical']))
    return result
