"""Make one standalone CPU probe from an audited linked slice and a lifted test.

Only selected clean C++ bodies are copied. Calls retain their runtime addresses.
Holes, data, and expected results are synthetic. Test byte credit is always zero.
"""
from families import *
import re,sys,types
import jump_tables
sys.path.insert(0,str(WORK/'work/vcs/headless'))
import make_cases as harness

RUNTIME=OUT.parent/'headless-r1/runtime/PPSSPPHeadless'
EXPECTED='607c909e19130801fa42ba3445ea3c7b16cd553ddf33f10749809ed4081a6711'
def audited(n,names):
    fs=verified(n)
    p=OUT/f'build-{n:04d}'
    symbols={k:int(v,16) for k,v in read(p/'symbols.json').items()}
    assert len({symbols[k] for k in names})==len(names)
    ref=Reference()
    pin=read(p/'raw-hashes.json')
    audit=read(OUT/'audit'/f'v2-build-{n:04d}.json')
    images={};relocs={}
    tables=read(p/'tables.json') if (p/'tables.json').exists() else {}
    for info in read(p/'summary.json')['links']:
        base=int(info['base'],16)
        assert not info['used_original_fallback'] and not info['complete_image']
        blob=(p/f'link-{base:08x}/slice.elf').read_bytes()
        assert sha(blob)==info['elf_sha256']
        elf=Elf(blob)
        text=elf.section('.text')
        assert elf.names['.text'].addr==base and sha(text)==info['text_sha256']
        pieces={}
        for name in sorted(names):
            pc=symbols[name]
            r=fs[pc];size=r['stock']
            assert r['name']==name and r['exact'] and audit['rows'][hx(pc)][:4]==[name,size,size,True]
            raw=(p/r['object']).read_bytes()
            assert sha(raw)==pin[r['object']]
            funcs,local=jump_tables.extract(ref,Elf(raw),r['unit'],symbols,tables)
            fn=funcs[name]
            if name in tables:
                # The guest receives the actual linked .rodata for this owner only.
                t=local[name]
                assert t==tables[name] and t['pc']==pc and t['address']==symbols[t['alias']]
                begin=t['address']+base-BASE
                offset=begin-elf.names['.rodata'].addr
                assert 0<=offset<=elf.names['.rodata'].size-t['bytes']
                payload=elf.section('.rodata')[offset:offset+t['bytes']]
                assert payload==jump_tables.image({name:t},base)
                assert all(pc+base-BASE<=v<pc+base-BASE+size for v, in struct.iter_unpack('<I',payload))
                pieces[begin]=payload
                relocs[t['alias']]=len(payload)//4
            assert sha(fn.body)==r['compiled_sha256']
            unlinked,targets=bind(ref,pc,fn,symbols)
            assert sha(unlinked)==r['bound_sha256']==r['stock_sha256']
            assert unlinked==ref.text[pc-BASE:pc-BASE+size]
            bound,shifted=bind(ref,pc,fn,symbols,base)
            assert targets==shifted
            assert json.loads(json.dumps(targets))==r['targets']
            body=text[pc-BASE:pc-BASE+size]
            assert body==bound
            pieces[pc-BASE+base]=body
            relocs[name]=len(targets)
        images[base]=pieces
    assert sorted(images)==[BASE,BASE+0x8000]
    return images,symbols,relocs

def wrapper(with_floats=False,stack_words=0):
    # Descriptor has 8 control words, 8 integer arguments and optionally
    # the raw single-precision words for f12 to f15. The wrapper restores
    # fixture input, runs a clean callee, then tests every fixture word.
    w=[]
    def emit(*values):w.extend(values)
    def lw(t,s,offset):emit(0x8c000000|(s<<21)|(t<<16)|offset)
    def sw(t,s,offset):emit(0xac000000|(s<<21)|(t<<16)|offset)
    def add(t,s,k):emit(0x24000000|(s<<21)|(t<<16)|(k&65535))
    def rr(d,s,t,op):emit((s<<21)|(t<<16)|(d<<11)|op)
    def more(t,pos):emit(0x14000000|(t<<21)|((pos-len(w)-1)&65535),0)
    add(29,29,-48);sw(31,29,44);sw(28,29,40);sw(4,29,32)
    lw(8,4,8);lw(9,4,12);lw(10,4,20)
    loop=len(w)
    lw(11,9,0);add(9,9,4);sw(11,8,0);add(8,8,4);add(10,10,-4);more(10,loop)
    lw(25,4,0);lw(28,4,4)
    if with_floats:
        for j in range(4):emit((49<<26)|(4<<21)|((12+j)<<16)|(64+4*j))
    # SNC's ninth and tenth integer arguments start at the incoming sp.
    # Keep the saved descriptor, gp and return address above this area.
    assert 0<=stack_words<=2
    for j in range(stack_words):
        lw(8,4,64+16*int(with_floats)+4*j)
        sw(8,29,4*j)
    for j in range(7,0,-1):lw(j+4,4,32+4*j)
    lw(4,4,32)
    emit(0x0320f809,0)
    lw(4,29,32);lw(28,29,40);lw(31,29,44)
    lw(8,4,24);lw(9,4,28)
    rr(2,2,8,0x26);rr(2,2,9,0x24)
    lw(8,4,8);lw(9,4,16);lw(10,4,20)
    loop=len(w)
    lw(11,8,0);lw(12,9,0)
    rr(11,11,12,0x26);rr(2,2,11,0x25)
    add(9,9,4);add(8,8,4);add(10,10,-4);more(10,loop)
    emit(0x03e00008);add(29,29,48)
    return b''.join(map(harness.U,w))

def fixture(base,pieces,sym,cases,negative=None):
    # Use a private binding for the harness address. Its source is unmodified.
    start=BASE
    data=start+0x2000
    gate=types.FunctionType(harness.probe.__code__,dict(harness.probe.__globals__,ADDR=start,DATA=data))
    end=max(k+len(v) for k,v in pieces.items())
    low=min(c.address for c in cases)
    high=max(c.address+len(c.before) for c in cases)
    assert data<=min(pieces) and end<=low and high<=0x09400000
    buf=bytearray((high-data+15)&~15)
    prior=data
    for addr,body in sorted(pieces.items()):
        off=addr-data
        assert prior<=addr and len(body)>0 and addr%4==len(body)%4==0
        prior=addr+len(body)
        buf[off:off+len(body)]=body
    with_floats=any(getattr(c,'fargs',()) for c in cases)
    stack_words=max(0,max(len(c.args) for c in cases)-8)
    rows=[]
    for i,c in enumerate(cases):
        assert c.address%4==0 and 0<len(c.before)==len(c.after) and not len(c.before)%4
        src=data+len(buf);buf.extend(c.before)
        dst=data+len(buf);buf.extend(c.after)
        if negative==('store',i):
            first=next(j for j,(a,b) in enumerate(zip(c.before,c.after)) if a!=b)
            buf[dst-data+first]^=1
        pc=sym[c.name]+base-BASE
        assert pc in pieces and len(c.args)<=10
        mask=0 if c.result is None else 0xffffffff
        expected=c.result or 0
        if negative==('return',i):
            assert mask
            expected^=1
        params=(pc,0x08bb1d60+base-BASE,c.address,src,dst,len(c.before),expected,mask,*c.args[:8])
        rows.append(('inspect',data+len(buf),0,0,0,0))
        buf.extend(struct.pack('<16I',*params,*([0]*(16-len(params)))))
        if with_floats:
            args=list(getattr(c,'fargs',()))
            assert len(args)<=4
            if negative==('farg',i):
                assert len(args)=={'setMotionRates':2,'setNearClip':1,'scaleLighting':1}[c.name]
                args[0]^=0x80000000
            buf.extend(struct.pack('<4I',*args,*([0]*(4-len(args)))))
        if stack_words:
            ext=list(c.args[8:])
            if negative==('stack',i):
                assert len(ext)==2
                ext[-1]^=1
            buf.extend(struct.pack('<'+str(stack_words)+'I',*ext,*([0]*(stack_words-len(ext)))))
    assert data+len(buf)+24*len(cases)<0x09a00000
    image,tag=gate({'inspect':wrapper(with_floats,stack_words)},buf,rows,1,False)
    if negative is not None:tag=tag.replace('-ok-','-value-')
    for addr,body in pieces.items():
        off=0x1000+addr-start
        assert image[off:off+len(body)]==body
    return image,tag

def make(n,name,check,suffix):
    assert __debug__ and filehash(RUNTIME)==EXPECTED
    lifted=ROOT_FAMILY/f'{name}-{n:04d}.json'
    record=check.replay(n)
    assert read(lifted)==record and not record['hooks'] and not record['stock_only']
    matched=verified(n)
    names=[matched[int(p,16)]['name'] for p in record['matched']]
    images,sym,relocs=audited(n,names)
    cases=list(check.fixtures())
    assert dict(Counter(c.name for c in cases))==record['calls']
    dest=OUT/'headless'/f'{name}-{n:04d}-{suffix}'
    assert re.fullmatch('[a-z0-9-]+',suffix)
    dest.mkdir(parents=True,exist_ok=False)
    spec=dict(build=n,cases=record['calls'],tests={},links={},relocations=relocs,
              scope='Isolated audited C++ only. No original bodies, game boot, graphics, save data or new matching credit.',
              audit=filehash(OUT/'audit'/f'v2-build-{n:04d}.json'),lifted=filehash(lifted),
              generator=filehash(Path(__file__)),header=filehash(Path(harness.__file__)),
              runner=filehash(Path(harness.__file__).with_name('bench.py')),runtime=EXPECTED)
    for base,pieces in sorted(images.items()):
        spec['links'][hx(base)]={hx(p):sha(v) for p,v in sorted(pieces.items())}
        rows=list(check.fixtures(base-BASE)) if name in ('glyph-page','clump') or getattr(check,'SHIFTED',False) else cases
        assert len(rows)==len(cases)
        if base==BASE:assert rows==cases
        index=next(i for i,c in enumerate(rows) if c.before!=c.after)
        choices=[('smoke' if base==BASE else 'family-shifted_base',None),
                 ('negative' if base==BASE else 'family-shifted_bad',('store',index))]
        idx=next((i for i,c in enumerate(rows) if c.result is not None and c.result),None)
        if idx is not None:
            choices.append(('family-return_bad_'+hx(base),('return',idx)))
        fp=next((i for i,c in enumerate(rows) if c.name in ('setMotionRates','setNearClip','scaleLighting') and getattr(c,'fargs',())),None)
        if fp is not None:
            choices.append(('family-float_bad_'+hx(base),('farg',fp)))
        extra=next((i for i,c in enumerate(rows) if c.name=='drawScaledStrips' and len(c.args)==10),None)
        if extra is not None:
            choices.append(('family-stack_bad_'+hx(base),('stack',extra)))
        for key,bad in choices:
            elf,tag=fixture(base,pieces,sym,rows,bad)
            (dest/(key+'.elf')).write_bytes(elf)
            spec['tests'][key]=dict(sha256=sha(elf),expected=tag,base=hx(base),negative=bad is not None,
                                    mutation=bad[0] if bad else None,row=bad[1] if bad else None)
    dump(dest/'cases.json',spec)
    print(dest,len(names),'audited bodies',sum(relocs.values()),'bindings',len(cases),'cases')
    return dest

def validate(folder):
    spec=read(folder/'cases.json');r=read(folder/'result.json')
    assert r['passed'] and r['cases']==spec and r['binary_sha256']==spec['runtime']==EXPECTED
    assert r['cpu_mhz']==333 and r['graphics']=='null' and 1<=r['workers']<=4
    assert filehash(Path(harness.__file__).with_name('bench.py'))==spec['runner']
    tests=spec['tests']
    for k,t in tests.items():
        assert filehash(folder/(k+'.elf'))==t['sha256']
        assert t['expected'].startswith('VCS-value-' if t['negative'] else 'VCS-ok-')
    assert sorted((c['cpu'],c['name'],c['marker']) for c in r['checks'])==sorted(
        (cpu,k,t['expected']) for cpu in ('interpreter','jit') for k,t in tests.items())
    print(folder.name,len(r['checks']),'CPU checks including deliberate wrong answers at both bases')
if __name__=='__main__':
    a=argparse.ArgumentParser()
    a.add_argument('revision',type=int)
    a.add_argument('suite',choices=('frame-index','glyph-page','clump','motion-core','span-tree','draw-math','projection','display-state','ownership','lighting'))
    a.add_argument('suffix')
    a.add_argument('--check',action='store_true')
    x=a.parse_args()
    assert re.fullmatch('[a-z0-9-]+',x.suffix)
    if x.check:validate(OUT/'headless'/f'{x.suite}-{x.revision:04d}-{x.suffix}')
    else:
        import frame_index_checks,glyph_page_checks,clump_checks
        import draw_math_checks,motion_core_checks,span_tree_checks
        import projection_checks
        suites={'frame-index':frame_index_checks,'glyph-page':glyph_page_checks,'clump':clump_checks}
        suites.update({'draw-math':draw_math_checks,'motion-core':motion_core_checks,'span-tree':span_tree_checks})
        suites['projection']=projection_checks
        if x.suite=='display-state':
            import display_state_checks
            suites['display-state']=display_state_checks
        if x.suite=='ownership':
            import ownership_checks
            suites['ownership']=ownership_checks
        if x.suite=='lighting':
            import lighting_checks
            suites['lighting']=lighting_checks
        make(x.revision,x.suite,suites[x.suite],x.suffix)
