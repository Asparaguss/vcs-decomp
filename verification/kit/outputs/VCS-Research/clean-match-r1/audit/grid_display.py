"""Independent data-flow and loader replay for the two radar strips."""
from disc import require
from snc_check import number
from layout import BASE
import struct
from collections import defaultdict,deque

OWNER=0x088178a0
POINTER=0x08bc7370
EXPECTED={
    'geDisplay':POINTER,'sceneHeap':0x08bc7230,'activateSceneHeap':0x089b9abc,
    'allocateImage':0x08abe57c,'copyList':0x089645dc,'openCursor':0x088df9d0
}

def graph(fn):
    # Work in word indices and keep a set of reaching definitions per register.
    # A branch is processed with its unconditional delay slot before either edge.
    require(len(fn.data)==126*4,'radar list extent')
    code=struct.unpack('<126I',fn.data)
    expected={28:(5,4,36),34:(4,4,31),43:(4,22,58),58:(4,18,76),112:(5,4,27)}
    calls={31,87,92,98}
    slots={28:0,31:0x2825,34:0x02002025,43:0xae240000,58:0x123a02,87:0x02002025,
           92:0x8fa5001c,98:0x34060004,112:0x26940004,124:0x27bd0050}
    require(code[4]==0xafb10024 and code[115]==0x8fb10024,'S1 stack location')
    require(code[18]==0x3c100000 and code[24]==0x26100000 and
            code[19]==0x3c110000 and code[25]==0x263e0000,'address formation')
    low={36:(35,5),40:(35,4),44:(43,4),50:(35,4),53:(43,4),55:(35,4),
         57:(43,4),64:(35,4),70:(43,4),73:(35,4),75:(43,4),79:(35,6),83:(43,5)}
    for j,(op,reg) in low.items():
        w=code[j]
        require((w>>26,w>>21&31,w>>16&31,w&65535)==(op,17,reg,0),'radar low operand')
    definitions=defaultdict(set)
    seen=set()
    work=deque([(0,None)])
    def apply(j,definition):
        w=code[j];op=w>>26
        seen.add(j)
        if j==25 or j in low:definitions[j].add(definition)
        if op==43:return definition
        if op==0:
            require((w&63) in {0,2,33,35,36,37},'radar ALU flow')
            dst=w>>11&31
        else:
            require(op in {9,10,13,15,35,36},'radar register flow')
            dst=w>>16&31
        if dst==17:
            require(j in (19,115),'unreviewed S1 overwrite')
            return j
        return definition
    processed=set()
    while work:
        j,definition=work.popleft()
        if (j,definition) in processed:continue
        processed.add((j,definition))
        require(0<=j<126 and j-1 not in slots,'jump into delay or outside')
        seen.add(j)
        if j in slots:
            w=code[j]
            require(code[j+1]==slots[j],'radar branch delay')
            definition=apply(j+1,definition)
            if j in calls:
                require(w==0x0c000000,'radar call')
            elif j in expected:
                dst=j+1+struct.unpack_from('<h',fn.data,j*4)[0]
                require((w>>26,w>>21&31,dst)==expected[j] and w>>16&31==0,'radar branch')
                work.append((dst,definition))
            else:
                require(j==124 and w==0x03e00008 and definition==115,'return register state')
                continue
            work.append((j+2,definition))
        else:
            work.append((j+1,apply(j,definition)))
    require(len(seen)==126 and set(definitions)==set(low)|{25}
            and all(s=={19} for s in definitions.values()),'ambiguous GE pointer definition')
    return low

def assemble(src,pc,fn,symbols,load_base):
    require(pc==OWNER,'GE owner address')
    for key,expected in EXPECTED.items():
        require(key in symbols and number(symbols[key])==expected,'wrong GE symbol')
    uses=graph(fn)
    wanted={18:(5,'sceneHeap'),24:(6,'sceneHeap'),19:(5,'geDisplay'),25:(6,'geDisplay'),
            31:(4,'activateSceneHeap'),87:(4,'allocateImage'),92:(4,'copyList'),98:(4,'openCursor')}
    wanted.update({i:(6,'geDisplay') for i in uses})
    rel={i:src.info[pc-BASE+i] for i in range(0,len(fn.data),4) if pc-BASE+i in src.info}
    out=bytearray(fn.data);used={}
    for off,kind,name in fn.refs:
        require(not off%4 and wanted.pop(off//4,None)==(kind,name),'radar binding identity')
        raw=struct.unpack_from('<I',out,off)[0]
        seg=0 if kind==4 else 1
        require(rel.pop(off,None)==kind+65536*seg and not raw&65535,'GE segment or addend')
        target=number(symbols[name])
        delta=target-BASE-src.seg[seg].rva
        require(0<=delta<src.seg[seg].memory,'radar target outside segment')
        loaded=delta if load_base is None else target-BASE+load_base
        if kind==4:
            require(loaded%4==0 and raw==0x0c000000,'radar call addend')
            value=loaded//4%0x4000000
        elif kind==5:
            value=(loaded+0x8000)//0x10000%65536
        else:value=loaded%65536
        struct.pack_into('<I',out,off,raw+value)
        used[str(off)]=[kind,name,target]
    require(not wanted and not rel,'incomplete radar bindings')
    return bytes(out),used
