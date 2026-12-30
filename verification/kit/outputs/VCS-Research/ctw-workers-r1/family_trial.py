"""Independent typed-family pilots in an isolated tree. No publication or queue changes."""
from pathlib import Path
import sys,os,struct,re,itertools,shutil,time,hashlib
from concurrent.futures import ThreadPoolExecutor
from difflib import SequenceMatcher
HERE=Path(__file__).resolve().parent
PROJECT=HERE.parents[2]
sys.path.insert(0,str(PROJECT/'work/vcs/engine/clean/tools'))
import workshop,objects as o,linkage,families,build
assert o.WORK.resolve()==PROJECT
def files(src):
    pins={}
    for path in sorted(src.rglob('*')):
        assert not path.is_symlink() and path.resolve().is_relative_to(src.resolve())
        if path.is_file():pins[path.relative_to(src).as_posix()]=o.filehash(path)
    return pins
def check_old(unit,files):
    for k,v in files.items():
        p=Path(k)
        if p.parts[0]!=unit:
            assert p.suffix in ('.h','.hpp') and o.filehash(o.ROOT/'src'/p)==v
def score(ref,records,syms,dest,fn):
    pc=syms[fn.name]
    src=records[pc]
    row=o.compare(ref,src,fn,syms)
    stock=ref.text[pc-o.BASE:pc-o.BASE+src['bytes']]
    raw=lambda blob:[j for j, in struct.iter_unpack('<I',blob)]
    row['approx_aligned']=sum(k.size for k in SequenceMatcher(None,raw(stock),raw(fn.body),autojunk=False).get_matching_blocks())
    if row['exact']:
        assert o.bind(ref,pc,fn,syms)[0]==stock
        for base in (o.BASE,o.BASE+0x8000):o.bind(ref,pc,fn,syms,base)
    return row
def run(family,unit,label,override):
    assert __debug__ and all(re.fullmatch('[a-z0-9_-]+',s) for s in [family,unit,label]+override)
    assert label.startswith('trial-') and not (o.RESEARCH/'local-worker/pause.request').exists()
    member=HERE/family
    if family in ('selector','list','reverse'):member=HERE/'held-revisions'/family
    src=member/'src'; folder=src/unit
    inputs=files(src)
    check_old(unit,inputs)
    unit_json=families.read(folder/'unit.json')
    names=unit_json['functions']
    syms={k:int(v,16) for table in (names,unit_json['imports']) for k,v in table.items()}
    assert len(syms)==len(names)+len(unit_json['imports']) and len(set(names.values()))==len(names)
    profiles=unit_json['profiles']
    assert len(profiles)==1 and (not override or len(override)==len(set(override)))
    file,profile=next(iter(profiles.items()))
    assert file==Path(file).name and file.endswith('.cpp')
    source=folder/file
    choices=override or [profile]
    assert all(k in o.PROFILES for k in choices)
    ref=o.Reference()
    wanted={syms[k] for k in names}
    records={}
    for pc,item in families.registry().items():
        if pc not in wanted:continue
        assert item['contiguous_from_entry']=='True' and item['section']=='.text'
        records[pc]=dict(pc=pc,bytes=int(item['bytes']),linear=True,section='.text')
    assert set(records)==wanted
    start=time.perf_counter()
    root=member/label
    root.mkdir()
    shutil.copyfile(__file__,root/'family_trial.py')
    o.dump(root/'inputs.json',dict(files=inputs,profiles={k:o.PROFILES[k] for k in choices},functions=names,
                                   imports=unit_json['imports'],tools=o.check_tools(),credit=0))
    with ThreadPoolExecutor(max_workers=3) as pool:
        futures={(profile,i):pool.submit(workshop.compile_profile,source,profile) for i in [1,2] for profile in choices}
        for profile in choices:
            print(profile,flush=True)
            data=[];scores=[];fs=[]
            for i in [1,2]:
                path=root/profile/str(i)
                path.mkdir(parents=True)
                try:raw,msg=futures[profile,i].result()
                except Exception as exc:
                    (path/'failure.txt').write_text(str(exc))
                    raise
                (path/'unit.o').write_bytes(raw)
                if msg:(path/'diagnostic.txt').write_bytes(msg)
                o.check_diagnostic(source,profile,msg)
                assert o.word(raw,36)==0x10a23001
                functions=o.Elf(raw).functions()
                assert set(names)<=set(functions)
                rows=[score(ref,records,syms,path,functions[name]) for name in sorted(names)]
                o.dump(path/'functions.json',rows)
                data.append(raw);scores.append(rows);fs.append(functions)
            assert scores[0]==scores[1] and o.canonical_debug_copy(data[0])==o.canonical_debug_copy(data[1])
            rows=scores[0]
            print(len(rows),sum(r['exact'] for r in rows),sum(r['stock'] for r in rows if r['exact']),
                  'B',[(r['name'],r['compiled'],r['approx_aligned']) for r in rows if not r['exact']][:3],flush=True)
            if not all(r['exact'] for r in rows):continue
            checks=[]
            for i,functions in enumerate(fs,1):
                dest=root/profile/str(i)
                hits={syms[name]:functions[name] for name in names}
                links=[linkage.link(ref,hits,syms,dest/f'link-{base:08x}',base) for base in (o.BASE,o.BASE+32768)]
                diff=linkage.objdiff_exact(ref,hits,syms,dest/'objdiff')
                summary=dict(links=links,objdiff=diff,verified=len(hits),bytes=sum(r['stock'] for r in rows),
                             relocations=sum(len(r['relocations']) for r in rows),credit=0,
                             functions=o.filehash(dest/'functions.json'),inputs=o.filehash(root/'inputs.json'))
                o.dump(dest/'summary.json',summary)
                checks.append(summary)
                print(i,summary['relocations'],'relocations',o.filehash(dest/'summary.json'),flush=True)
            assert checks[0]==checks[1]
    assert all((root/p/'1/summary.json').is_file() for p in choices)
    assert files(src)==inputs
    check_old(unit,inputs)
    o.dump(root/'finish.json',dict(seconds=time.perf_counter()-start,source=o.filehash(source),api_calls=0,credit=0))
if __name__=='__main__':run(*sys.argv[1:4],sys.argv[4:])
