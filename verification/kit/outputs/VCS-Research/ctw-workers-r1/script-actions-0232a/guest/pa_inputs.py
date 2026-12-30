"""Independent trial, clean build and relocated stock reader. Every identity below is pinned per group.

The reader accepts only roots whose relocations, callers, modeled services and executed helpers are
listed in the frozen proof. It rebuilds both linked images from the reference executable.
"""
import hashlib, json, re, struct, sys
from pathlib import Path


if not __debug__ or not sys.dont_write_bytecode or not sys.flags.isolated:
    raise RuntimeError('Use the isolated launcher with assertions enabled and bytecode writes disabled')

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[4]
LAB = HERE.parents[1]
RESEARCH = LAB.parent
OUT = RESEARCH/'clean-match-r1'
TOOLS = ROOT/'work/vcs/engine/clean/tools'
SUPPORT = RESEARCH/'snc-stack-vcs-r1/retained-guest'
sha = lambda x: hashlib.sha256(x).hexdigest()
hx = lambda pc: f'{pc:08x}'
canonical = lambda obj: (json.dumps(obj,sort_keys=True,indent=2)+'\n').encode()


def checked(path,pin):
    assert path.resolve(strict=True)==path and path.is_relative_to(ROOT)
    data=path.read_bytes()
    assert sha(data)==pin,path
    return data


def unique(pairs):
    r=dict(pairs)
    assert len(pairs)==len(r),'Duplicate key'
    return r


def read(path,pin=None):
    assert path.resolve(strict=True)==path and path.is_relative_to(ROOT)
    return json.loads(checked(path,pin) if pin else path.read_bytes(),object_pairs_hook=unique)


checked(TOOLS/'reference.py','f49b55e64b903a8d7aaca45402fb423081a4ca5600e2c61e6fc594ff86e0dcd4')
checked(TOOLS/'objects.py','34ac5f600ebf7b29fcf3e170aa07437af46e08e9988bfb5d1df5bbdf95c262bd')
sys.path.insert(0,str(TOOLS))
import objects as obj
import reference as ref
from reference import BASE, word
assert Path(obj.__file__).resolve()==TOOLS/'objects.py' and Path(ref.__file__).resolve()==TOOLS/'reference.py'
BASES = BASE,BASE+0x8000

STAGE=HERE.parent
PROOF='ecb13fe22aafb2dd117348440274cfa11c02bd07084323016f7e02d004be82d9'
INITIAL=232
HEADERS='8d83d9a1bcb82833be8d938f5d26652d5567fb05a584e41094a4a9c9e014e8b9'
INPUT_SHA='9baaa3166f84995088a43a56b921f154359dbcbda74dafcb4c2b23a58f99b7ac'
SUMMARY_SHA='e2b273d89b23c7dc929106ec1cadb0587995022f2f8c25d7a9727586e3582366'
OBJECT_SHA='697743d7e4dc4865f374d7d94e5ac05a98ea818417edb325f74714db57769ca8'
UNIT='script_actions'
SOURCE='script.cpp'
DEFAULT='gp'
COUNT=3
BYTES=296
BINDINGS=22
P=read(STAGE/'proof.json',PROOF)
assert P['baseline']==INITIAL and P['inputs']==HEADERS and P['credit']==0
assert P['trial_inputs']==INPUT_SHA and P['trial_summary']==SUMMARY_SHA and P['object_sha']==OBJECT_SHA
assert P['profiles']=={SOURCE:DEFAULT} and P['symbolic_review']==[]
audit=read(OUT/f'audit/v2-build-{INITIAL:04d}.json',P['audit'])
assert audit['pins']['inputs']==HEADERS
BASELINE=read(OUT/f'build-{INITIAL:04d}/inputs.json',HEADERS)['sources']
assert all(BASELINE[k]==v for k,v in P['controls'].items())
GP=0x08bb1d60
TARGETS={n:int(x,16) for n,x in P['functions'].items()}
IMPORTS={n:int(x,16) for n,x in P['imports'].items()}
AUX={k:(int(a,16),n,pin)for k,(a,n,pin)in P['helpers'].items()}
DEPEND={k:t[0]for k,t in AUX.items()}
BOUND={k:int(a,16) for k,(a,n,pin) in P['boundaries'].items()}
TRAP={k:int(a,16) for k,(a,n,pin) in P['excluded'].items()}
DATA=set(P['data'])
assert set(P['imports'])==(set(IMPORTS)&(set(DEPEND)|set(BOUND)|set(TRAP)))|DATA
assert all(IMPORTS[k]==v for t in (DEPEND,BOUND,TRAP) for k,v in t.items() if k in IMPORTS)
EXTRA={k:int(a,16) for k,a in P.get('helper_data',{}).items()}
assert not set(EXTRA)&(set(TARGETS)|set(IMPORTS)|set(DEPEND)|set(BOUND)|set(TRAP))
SYMBOLS={**TARGETS,**IMPORTS,**DEPEND,**BOUND,**TRAP,**EXTRA}
code=[SYMBOLS[k] for k in (*TARGETS,*DEPEND,*BOUND,*TRAP)]
assert len(code)==len(set(code)) and all(not v%4 for v in code)
PRIOR=read(OUT/f'build-{INITIAL:04d}/symbols.json',audit['pins']['symbols'])
assert all(PRIOR[k]==hx(v) for k,v in SYMBOLS.items() if k in PRIOR)
assert set(P['roots'])=={hx(x)for x in TARGETS.values()}
RELOCS={k:[tuple(t)for t in v]for k,v in P['relocs'].items()}
FIXED={k:[tuple(t)for t in v]for k,v in P['helper_relocs'].items()}
assert set(RELOCS)==set(TARGETS) and set(FIXED)==set(AUX)
assert {s for v in RELOCS.values()for j,t,s in v}<=set(IMPORTS)|set(TARGETS)
assert sum(map(len,RELOCS.values()))==BINDINGS and all(RELOCS.values())
JOBS={}
for n,pc in TARGETS.items():
    root=P['roots'][hx(pc)]
    JOBS[n]=dict(pc=hx(pc),size=root['size'],reference=root['stock'],relocs=RELOCS[n],
                 symbols={n:pc,**{s:SYMBOLS[s]for j,k,s in RELOCS[n]}})
assert COUNT==len(JOBS) and BYTES==sum(r['size'] for r in JOBS.values())
# Absolute addresses that the original code builds from two immediates.
LITERALS={SYMBOLS[s]for v in (*RELOCS.values(),*FIXED.values()) for j,k,s in v if k in (5,6)}


def context(stock):
    """Direct callers of every root, and the bodies behind each modeled or trapped service."""
    assert GP==BASE+stock.gp
    for name,pc in TARGETS.items():
        row=P['roots'][hx(pc)]
        calls=[j for j,t in sorted(stock.fixes.items()) if t&255==4 and j<len(stock.text)
               and (word(stock.text,j)&0x3ffffff)*4==pc-BASE]
        assert P['sites'][hx(pc)]==[hx(j+BASE) for j in calls]
        assert all(word(stock.text,j)>>26==3 for j in calls)
        for caller,(n,pin) in row['callers'].items():
            at=int(caller,16)-BASE
            assert sha(stock.text[at:at+n])==pin and any(at<=j<at+n for j in calls)
        assert all(any(int(c,16)-BASE<=j<int(c,16)-BASE+n for c,(n,_) in row['callers'].items()) for j in calls)
    for address,size,pin in (*P['boundaries'].values(),*P['excluded'].values()):
        at=int(address,16)-BASE
        assert sha(stock.text[at:at+size])==pin
    for name,(address,n,pin) in P['constants'].items():
        assert address==hx(SYMBOLS[name])
        assert sha(literal(stock,SYMBOLS[name],n))==pin


def literal(stock,address,n):
    at=address-BASE
    for name,sec in stock.byname.items():
        if sec.addr<=at and at+n<=sec.addr+sec.size and sec.addr and sec.kind==1:
            return stock.data(name)[at-sec.addr:at-sec.addr+n]
    raise AssertionError('No initialized section at '+hx(address))


def stock_images(stock,base):
    assert base in BASES
    context(stock)
    images={}
    def one(name,pc,n,pin,seq):
        start=pc-BASE
        b=bytearray(stock.text[start:start+n])
        assert len(b)==n and sha(b)==pin
        sites={k:stock.fixes[start+k]for k in range(0,n,4) if start+k in stock.fixes}
        assert sorted(sites)==sorted(j for j,k,s in seq if k!=7)
        reads={j:struct.unpack_from('<h',b,j)[0]for j in range(0,n,4)
               if (word(b,j)>>21)&31==28 and word(b,j)>>26 in (9,32,33,35,36,37,40,41,43,49,57)}
        assert reads=={j:SYMBOLS[s]-GP for j,k,s in seq if k==7}
        assert sorted(j for j,k,s in seq if k==4)==[j for j in range(0,n,4) if word(b,j)>>26 in (2,3)]
        # These three handlers retain a single upper address across two distinct lows.
        param='scriptParameters_08bc7408'
        first,second={'assignAction_08807fb0':(28,40),'assignPeerTask_08808a30':(16,48),
                      'dispatchByte_088867a0':(28,32)}[name]
        assert SYMBOLS[param]==0x08bc7408
        assert [(i,k) for i,k,a in seq if k in (5,6)]==[(8,5),(first,6),(second,6)]
        assert all(a==param for i,k,a in seq if k in (5,6))
        saved=obj.script_lifetime(bytes(b),8,first,second)
        upper={}
        for j,k,s in sorted(seq,key=lambda t:(t[2],t[0])):
            target=SYMBOLS[s]
            orig=target-BASE
            dest=orig+base
            ins=word(b,j)
            if k==7:
                assert -32768<=target-GP<32768
                continue
            if k==4:
                assert sites.pop(j)==4 and ins==(3<<26)|(orig>>2)
                value=(3<<26)|(dest>>2)
            else:
                assert k in (5,6)
                record=sites.pop(j)
                seg=record>>16
                assert record&255==k
                disp=orig-stock.segments[seg][2]
                assert 0<=disp<stock.segments[seg][5]
                if k==5:
                    assert ins>>21==15<<5 and s not in upper
                    upper[s]=(ins>>16)&31
                else:
                    assert ins>>26 in (9,32,33,35,36,37,40,41,43,49,57)
                    assert s==param and upper[s]==saved==(ins>>21&31)
                    if j==first:
                        assert ins>>26==9 and (ins>>16&31)!=saved
                    else:
                        assert j==second and ins>>26==35
                        upper.pop(s)
                operand=((disp+32768)>>16)&65535 if k==5 else disp&65535
                assert ins&65535==operand
                value=(ins&0xffff0000)|(((dest+32768)>>16)&65535 if k==5 else dest&65535)
            struct.pack_into('<I',b,j,value)
        assert not sites and not upper
        images[name]=bytes(b)
    for name,pc in TARGETS.items():one(name,pc,JOBS[name]['size'],JOBS[name]['reference'],RELOCS[name])
    for name,args in AUX.items():one(name,*args,FIXED[name])
    return images


def linked(stock,images,folder,summary,names,functions):
    """Check raw SNC bodies, their REL inputs, real linked symbol addresses and full text."""
    links=summary['links']
    assert [r['base'] for r in links]==list(map(hx,BASES))
    diff=summary.get('normalized',summary.get('objdiff'))
    assert diff['functions']==diff['normalized_exact']>=len(names)
    checked(folder/'objdiff/diff.json',diff['output_sha256'])
    records={}
    for base,r in zip(BASES,links,strict=True):
        assert not r['used_original_fallback'] and not r['complete_image']
        path=folder/('link-'+hx(base))
        elf=obj.Elf(checked(path/'slice.elf',r['elf_sha256']))
        rel=obj.Elf(checked(path/'slice.o',r['input_sha256'])).functions()
        text=elf.section('.text')
        assert elf.names['.text'].addr==base and sha(text)==r['text_sha256']
        assert not any(sec.kind in (4,9) and sec.info==elf.names['.text'].index and sec.size for sec in elf.sections)
        assert len(rel)==r['functions']==diff['functions']
        assert sum(len(f.body) for f in rel.values())==4*r['words_compared']
        observed={}
        for name in names:
            pc=TARGETS[name]
            row=JOBS[name]
            syms=row['symbols']
            n=row['size']
            sym=unique([(s.name,s) for s in elf.symbols if s.name in syms or s.name=='_gp'])
            assert sym['_gp'].offset==base+stock.gp
            assert all(sym[k].offset==v+base-BASE for k,v in syms.items())
            assert sym[name].length==n and sym[name].section==elf.names['.text'].index
            fn=functions[name]
            assert rel[name].section==fn.section=='.text' and rel[name].offset==pc-BASE
            assert (rel[name].body,rel[name].relocs)==(fn.body,fn.relocs)
            assert len(fn.body)==n and fn.relocs==tuple(map(tuple,row['relocs']))
            assert all((word(fn.body,j)==3<<26 if k==4 else not word(fn.body,j)&65535) for j,k,s in fn.relocs)
            raw,targets=obj.bind(stock,pc,fn,syms)
            assert sha(raw)==row['reference'] and raw==stock.text[pc-BASE:pc-BASE+n]
            bound,roles=obj.bind(stock,pc,fn,syms,base)
            assert roles==targets=={j:(k,s,syms[s]) for j,k,s in row['relocs']}
            for callee in set(syms)-{name}:
                try:obj.bind(stock,pc,fn,{**syms,callee:syms[callee]+4},base)
                except obj.Reject as ex:
                    kinds={t for _,t,k in row['relocs'] if k==callee}
                    if callee=='scriptParameters_08bc7408':
                        assert kinds=={5,6} and str(ex)=='shared script destination'
                    else:assert str(ex) in {{4:'jump target',5:'HI/LO target',6:'HI/LO target',7:'wrong GP target'}[k] for k in kinds}
                else:raise AssertionError('Changed target accepted')
            body=text[pc-BASE:pc-BASE+n]
            assert body==bound==images[base][name]
            images[base][name]=body
            observed[name]=sha(body)
        records[hx(base)]=dict(input_sha256=r['input_sha256'],elf_sha256=r['elf_sha256'],
                              text_sha256=r['text_sha256'],bodies=observed)
    return dict(directory=folder.relative_to(ROOT).as_posix(),summary=ref.filehash(folder/'summary.json'),
                links=records,objdiff=diff['output_sha256'])


def verify_grade(name,row,fn):
    r=JOBS[name]
    assert row['name']==name and row['pc']==r['pc'] and row['exact']
    assert row['compiled']==row['stock']==r['size'] and row['relocations']==list(map(list,r['relocs']))
    assert row['compiled_sha256']==sha(fn.body) and row['bound_sha256']==row['stock_sha256']==r['reference']
    assert fn.relocs
    assert row['targets']=={str(j):[k,s,r['symbols'][s]] for j,k,s in r['relocs']}


def emission(raw):
    fn=obj.Elf(raw).functions()
    extra=P['local_helpers']
    assert set(fn)==set(TARGETS)|set(extra)
    for k,item in extra.items():
        v=fn[k]
        assert v.section=='.text' and item==dict(offset=v.offset,bytes=len(v.body),
             sha256=sha(v.body),relocs=list(map(list,v.relocs)))
    return fn


def trial_inputs(profile):
    assert profile==DEFAULT
    root=STAGE/'trial-01'
    cfg=read(root/'inputs.json',INPUT_SHA)
    assert cfg['functions']==P['functions'] and cfg['imports']==P['imports']
    assert cfg['profiles'][profile]==obj.PROFILES[profile] and cfg['credit']==0
    assert P['source']==cfg['files'][UNIT+'/'+SOURCE]
    for key,pin in cfg['files'].items():checked(STAGE/'src'/key,pin)
    assert {k.removeprefix('src/') for k in P['dependencies']}=={k for k in cfg['files'] if not k.startswith(UNIT+'/')}
    for k,pin in P['dependencies'].items():
        assert pin==BASELINE[k]==cfg['files'][k.removeprefix('src/')]
    return root/profile,INPUT_SHA,cfg['files']


def trial_images(stock,images,trial,profile):
    assert str(trial) in ('1','2')
    root,digest,files=trial_inputs(profile)
    folder=root/str(trial)
    other=root/str(3-int(trial))
    summary=read(folder/'summary.json',SUMMARY_SHA)
    assert summary['inputs']==digest and read(other/'summary.json',SUMMARY_SHA)==summary
    assert summary['bytes']==BYTES and summary['verified']==COUNT and summary['credit']==0
    assert summary['relocations']==BINDINGS
    raw=(folder/'unit.o').read_bytes()
    normalized=obj.canonical_debug_copy(raw)
    # Same-build pair equality still covers all bytes except the allowed debug timestamp.
    assert normalized==obj.canonical_debug_copy((other/'unit.o').read_bytes())
    # Use the project cross-checkout rule for the historical debug path only.
    from fingerprint import fingerprint
    assert fingerprint(obj,raw)=='19e42d6407141c6a4af12b0ddcd3cc98ed2159f0e6fffaa34f580b3afc69d4ff'
    assert OBJECT_SHA=='697743d7e4dc4865f374d7d94e5ac05a98ea818417edb325f74714db57769ca8'
    fn=emission(raw)
    grades=unique([(r['name'],r) for r in read(folder/'functions.json',summary['functions'])])
    assert set(grades)==set(TARGETS)
    for n,row in grades.items():verify_grade(n,row,fn[n])
    return dict(**linked(stock,images,folder,summary,TARGETS,fn),object=sha(raw),
                sources=files,inputs=digest,profile=profile)


def clean_images(stock,images,revision,digest,profile):
    _,trial_pin,files=trial_inputs(profile)
    assert type(revision) is int and INITIAL<revision<10000 and re.fullmatch('[0-9a-f]{64}',digest)
    folder=OUT/f'build-{revision:04d}'
    audit_path=OUT/'audit'/('v2-'+folder.name+'.json')
    audit=read(audit_path)
    assert audit['build']==folder.name and audit['linked']==list(map(hx,BASES))
    assert audit['pins']['summary']==digest
    data={name:read(folder/(name+'.json'),pin) for name,pin in audit['pins'].items()}
    assert all(data['inputs']['sources'][k]==v for k,v in P['controls'].items())
    rows=unique([(r['pc'],r) for r in data['functions']])
    functions,objects={},{}
    for name,r in JOBS.items():
        pc=r['pc']
        row=rows[pc]
        assert row['profile']==profile and row['canonical']==pc
        assert audit['rows'][pc][:4]==[name,r['size'],r['size'],True]
        assert all(data['symbols'][k]==hx(v) for k,v in r['symbols'].items())
        assert row['unit']==UNIT+'/'+SOURCE
        unit='src/'+row['unit']
        source=files[row['unit']]
        assert data['inputs']['sources'][unit]==source
        path=OUT/'source-snapshots'/folder.name/unit
        checked(path if path.is_file() else TOOLS.parent/unit,source)
        for k,v in files.items():assert data['inputs']['sources']['src/'+k]==v
        key=row['object']
        objects[key]=data['raw-hashes'][key]
        raw=checked(folder/key,objects[key])
        fn=emission(raw)[name]
        verify_grade(name,row,fn)
        functions[name]=fn
    return dict(**linked(stock,images,folder,data['summary'],list(TARGETS),functions),
                audit=ref.filehash(audit_path),objects=objects,trial=trial_pin,profile=profile)


def inputs(*,trial=None,build=None,digest=None,profile=DEFAULT):
    assert (trial is None or build is None) and (build is None)==(digest is None) and profile==DEFAULT
    stock=obj.Reference()
    images={b:stock_images(stock,b) for b in BASES}
    proof=dict(input='relocated_stock',prx=ref.PIN['prx'],roots=P['roots'],imports=P['imports'],
               baseline_inputs=HEADERS,proof=PROOF,helpers=P['helpers'],boundaries=P['boundaries'],
               excluded=P['excluded'],local_helpers=P['local_helpers'],constants=P['constants'],
               original={hx(b):{n:sha(v) for n,v in d.items()} for b,d in images.items()})
    if trial is not None:
        proof.update(input='trial',trial=int(trial),candidate=trial_images(stock,images,trial,profile))
    if build is not None:
        proof.update(input='clean',build=build,candidate=clean_images(stock,images,build,digest,profile))
    return images,proof
