"""Emit executable register-level Python blocks for the stock Allegrex image.
Each block preserves guest addresses and computes control before its delay slot.
No original names or types are inferred. Guest addresses never become host pointers.
"""
from pathlib import Path
import collections,json,sqlite3,struct,hashlib
base=Path(__file__).resolve().parents[4]/'outputs/VCS-Research/whole-engine-r1'
M=0xffffffff
def expand(pc,w,name,operand):
    op=w>>26;s=w>>21&31;t=w>>16&31;d=w>>11&31;h=w>>6&31;fn=w&63
    a,b=f'r[{s}]' if s else '0',f'r[{t}]' if t else '0'
    u=w&65535;i=u-65536 if u>=32768 else u
    addr=f'({a}+({i}))&M'
    def put(k,x):return f'r[{k}]=({x})&M' if k else f'_={x}'
    def branch(expr,likely=False,link=False):
        to=pc+4+4*i
        return ('r[31]='+hex(pc+8)+'; ' if link else '')+f'n={to:#x} if {expr} else {pc+8:#x}',to,likely
    if op in (2,3):
        to=(w&0x3ffffff)*4|((pc+4)&0xf0000000)
        return (f'r[31]={pc+8:#x}; ' if op==3 else '')+f'n={to:#x}',to,False
    if op in (4,5,6,7,20,21,22,23):
        return branch([f'{a}=={b}',f'{a}!={b}',f'I({a})<=0',f'I({a})>0'][op&3],op>=20)
    if op==1:return branch(f'I({a})'+('>=0' if t&1 else '<0'),bool(t&2),t==16)
    if op in (17,18) and s==8:
        flag='m.cond' if op==17 else f'(m.cc & {1<<(t>>2)})'
        return branch(('' if t&1 else 'not ')+flag,bool(t&2))
    if op==0:
        if not w:return 'pass'
        if fn in (8,9):return f'n={a}'+(f'; r[{d}]={pc+8:#x}' if fn==9 and d else ''),None,False
        if fn in (10,11):return f'if {b}'+('==0' if fn==10 else '!=0')+': '+put(d,a)
        if fn==13:return f'raise Stop("break at {pc:08x}")'
        if fn==15:return 'm.barriers+=1'
        if fn==17:return f'm.hi={a}'
        if fn in (24,25,26,27):return f'm.hilo({fn},{a},{b})'
        x={0:f'{b}<<{h}',2:f'ror({b},{h})' if s else f'{b}>>{h}',3:f'I({b})>>{h}',4:f'{b}<<({a}&31)',
           6:f'ror({b},{a})' if h else f'{b}>>({a}&31)',7:f'I({b})>>({a}&31)',
           16:'m.hi',18:'m.lo',22:f'32-({a}).bit_length()',32:f'checked(I({a})+I({b}))',
           33:f'{a}+{b}',34:f'checked(I({a})-I({b}))',35:f'{a}-{b}',36:f'{a}&{b}',
           37:f'{a}|{b}',38:f'{a}^{b}',39:f'~({a}|{b})',42:f'I({a})<I({b})',43:f'{a}<{b}',
           44:f'max(I({a}),I({b}))',45:f'min(I({a}),I({b}))'}[fn]
        return put(d,x)
    if op in (9,10,11,12,13,14,15):
        return put(t,{9:f'{a}+({i})',10:f'I({a})<{i}',11:f'{a}<{i&M}',12:f'{a}&{u}',13:f'{a}|{u}',14:f'{a}^{u}',15:str(u<<16)}[op])
    if op==31:
        if name=='ext':return put(t,f'({a}>>{h})&{(1<<(d+1))-1}')
        if name=='ins':
            mask=((1<<(d-h+1))-1)<<h
            return put(t,f'({b}&{~mask})|(({a}<<{h})&{mask})')
        if name=='seb':return put(d,f'(({b}&255)^128)-128')
        if name=='bitrev':return put(d,f'reverse({b})')
    if op in (32,33,35,36,37):return put(t,f'm.load({addr},{1<<(op&3) if op!=35 else 4},{op in (32,33)})')
    if op in (40,41,43):return f'm.store({addr},{b},{ {40:1,41:2,43:4}[op]})'
    if op in (34,38):return put(t,f'm.merge({addr},{b},{op==34},False)')
    if op in (42,46):return f'm.merge({addr},{b},{op==42},True)'
    if op==47:return 'm.barriers+=1'
    if op==49:return f'f[{t}]=m.load({addr},4)'
    if op==57:return f'm.store({addr},f[{t}],4)'
    if op==17:
        if s==0:return put(t,f'f[{d}]')
        if s==4:return f'f[{d}]={b}'
        if s==2:return put(t,'m.fcsr')
        if s==6:return f'm.fcsr={b}'
        return f'm.scalar({name!r},{h},{d},{t})'
    if name in ('mfv','mtv','mfvc'):
        if name=='mfvc':return put(t,'m.cc')
        reg=operand.split(',')[1]
        if name=='mfv':return put(t,f'm.v[reg({reg!r})]')
        return f'm.v[reg({reg!r})]={b}'
    if name.startswith(('lv.','sv.')):
        reg=operand.split(',')[0]
        return f'm.vector_memory({reg!r},({a}+({i&~3}))&M,{4 if name.endswith("q") else 1},{name[0]=="s"})'
    if name.startswith('v'):return f'm.vector({name!r},{operand!r})'
    raise ValueError((hex(pc),hex(w),name))
def generate():
    import sys
    audit=base.parent/'clean-match-r1/audit'
    sys.path.insert(0,str(audit))
    import snc_check_v2
    source=snc_check_v2.Source()
    target=base/'lifted'
    target.mkdir(parents=True,exist_ok=False)
    starts=set()
    code={}
    owners={}
    opcounts=collections.Counter()
    words=source.loaded(0x08804000)
    meta=json.loads((audit/'decoder.json').read_bytes())
    # This table selects the operation and register spelling for extended
    # instructions. All words and addresses come from the supplied module.
    def decode(w):
        op=w>>26
        if op==17 and (w>>21&31) not in [0,2,4,6,8]:
            return meta["labels"][str(w&0xffe0003f)],""
        if op==31:
            key=str(w&0xfc00003f if w&63!=32 else w&0xfc0007ff)
            return meta["labels"][key],""
        if op not in (0,1,2,3,4,5,6,7,9,10,11,12,13,14,15,17,20,21,22,23,31,32,33,34,35,36,37,38,40,41,42,43,46,47,49,57) and not (op==18 and (w>>21&31)==8):
            return meta["vector"][hashlib.sha256(struct.pack('<I',w)).hexdigest()[:20]]
        return 'op'+str(op),''
    def add(pc,w,entry):
        name,operand=decode(w)
        text=expand(pc,w,name,operand)
        if isinstance(text,tuple):
            starts.add(pc+8)
            if text[1]!=None:starts.add(text[1])
        assert pc not in code
        owners[pc]=entry;code[pc]=text;opcounts[name]+=1
    for entry,spans in source.ranges.items():
        starts.add(int(entry,16))
        for lo,hi in spans:
            starts.add(lo)
            for pc in range(lo,hi,4):
                at=pc-0x08804000
                w=struct.unpack_from('<I',words if at<len(words) else source.raw,
                                     at if at<len(words) else at+128)[0]
                add(pc,w,entry)
    for at in range(0,len(words),4):
        pc=0x08804000+at
        if pc not in code:
            if owners.get(pc-4)!='unassigned':starts.add(pc)
            add(pc,struct.unpack_from('<I',words,at)[0],'unassigned')
    assert all(pc in code for pc in range(0x08804000,0x08804000+len(words),4))
    starts.add(0x08b54ae4)
    blocks={};missing=[];coverage=set()
    # Split long arithmetic stretches as well, so cold compilation is bounded.
    for pc in code:
        if not pc%512 and not isinstance(code.get(pc-4),tuple):starts.add(pc)
    with (target/'blocks.py').open('wb') as out:
        for start in sorted(starts.intersection(code)):
            lines=[f'# stock function {owners[start]}',f'def b_{start:08x}(m):','    r,f=m.r,m.f']
            pc=start
            while pc in code:
                stmt=code[pc];coverage.add(pc)
                if isinstance(stmt,tuple):
                    branch,dest,likely=stmt
                    lines.append('    '+branch)
                    delay=code.get(pc+4)
                    if isinstance(delay,str):
                        if likely:
                            # Annul on a false condition, including branches to PC+8.
                            cond=branch.split(' if ')[1].rsplit(' else ',1)[0]
                            lines[-1]='    taken=bool('+cond+')'
                            lines.append('    if not taken:return '+hex(pc+8))
                            lines.append('    n='+hex(dest))
                        lines.append('    '+delay);coverage.add(pc+4)
                    else:
                        missing.append(hex(pc));lines.append('    raise Stop("unavailable delay slot")')
                    lines.append('    return n');break
                lines.append('    '+stmt);pc+=4
                if pc in starts or pc not in code:
                    lines.append('    return '+hex(pc));break
            src=('\n'.join(lines)+'\n\n').encode()
            compile(src,f'block_{start:08x}','exec')
            blocks[f'{start:08x}']=(out.tell(),len(src));out.write(src)
    (target/'offsets.json').write_text(json.dumps(blocks))
    summary=dict(entries=len(owners),blocks=len(blocks),missing_delay=missing,missed=len(code.keys()-coverage),
                 decoder_classes=len(opcounts),source_sha256=hashlib.sha256((target/'blocks.py').read_bytes()).hexdigest())
    (target/'coverage.json').write_text(json.dumps(summary,indent=2))
    assert summary['source_sha256']=='d3232eff4b2205c503aeeea1ace601c7aced2d66540129e3fc755e2f0b8b2d04'
    assert hashlib.sha256((target/'offsets.json').read_bytes()).hexdigest()=='70c6a5f3016d4401b55130f6d1a124716574cf155db747e7810af7b4f8116702'
    assert len(owners)==900477 and len(blocks)==183593 and not summary['missed'] and not missing
    print(str(summary)[:460])
if __name__=='__main__':generate()
