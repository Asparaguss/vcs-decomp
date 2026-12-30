"""Build the clean C++ units and compare full function ranges. Offline only."""
from __future__ import annotations
from reference import *
from objects import *
from link_jobs import complete
from reproduction import compare_outputs
import census, argparse, re, sys, traceback, os
import jump_tables
from concurrent.futures import ThreadPoolExecutor
from contextlib import nullcontext
from cpu_budget import Budget

SRC=ROOT/'src'
def config():
    files={}
    modules={}
    namespace={}
    declarations={}
    places={}
    for path in sorted(SRC.glob('*/unit.json')):
        cfg=json.loads(path.read_bytes())
        key=path.parent.name
        assert set(cfg['symbolic_review'])<=cfg['functions'].keys()
        assert set(cfg['profiles'])=={p.name for p in path.parent.glob('*.cpp')},key
        for n,pc in list(cfg['functions'].items())+list(cfg['imports'].items()):
            assert re.fullmatch('[a-zA-Z_]\\w*',n) and re.fullmatch('[0-9a-f]{8}',pc)
            if n in namespace:assert namespace[n]==int(pc,16),n
            namespace[n]=int(pc,16)
        for n,pc in cfg['functions'].items():
            assert n not in declarations and pc not in places,(path,n,pc,places.get(pc))
            declarations[n]=key
            places[pc]=n
        for name,profile in cfg['profiles'].items():
            path2=path.parent/name
            assert path2.resolve().parent==path.parent and profile in PROFILES
            files[path2]=profile
        modules[key]=cfg
    assert files and set(SRC.rglob('*.cpp'))==set(files)
    return files,modules,namespace,declarations

def pin_sources():
    relevant=[f for f in ROOT.rglob('*') if f.suffix in ('.hpp','.cpp','.h','.c','.py','.json') and f.is_file()]
    return {f.relative_to(ROOT).as_posix():filehash(f) for f in sorted(relevant)}

def metrics(ref,functions,gaps,rows):
    baseline=census.summarize(ref,functions,gaps)
    exact={int(r['pc'],16):r for r in rows if r['exact']}
    assert len(exact)==sum(bool(r['exact']) for r in rows)
    metrics={}
    for name in ('game','support','library','unknown','all'):
        fs=[v for v in functions.values() if name=='all' or v['category']==name]
        opened=[f for f in fs if f['pc'] in exact]
        symbolic=[f for f in opened if exact[f['pc']]['symbolic']]
        def size(set_,unique=False):
            if unique:return sum({(f['category'],f['identity']):f['bytes'] for f in set_}.values())
            return sum(f['bytes'] for f in set_)
        physical=size(fs)+(sum(b-a for a,b in gaps) if name=='all' else 0)
        metrics[name]=dict(physical_bytes=physical,matched_bytes=size(opened),unmatched_bytes=physical-size(opened),
            raw_object_bytes=size([f for f in opened if exact[f['pc']]['object_identical']]),
            requires_binding_bytes=size([f for f in opened if not exact[f['pc']]['object_identical']]),
            exact_entries=len(opened),symbolic_entries=len(symbolic),mapped_entries=len(fs),
            distinct_mapped_bytes=size(fs,True),m1_bytes=size(opened,True),m2_bytes=size(symbolic,True))
    assert metrics['all']['physical_bytes']==baseline['executable_bytes']
    for sec in baseline['sections']:
        hits=sum(r['stock'] for p,r in exact.items() if functions[p]['section']==sec)
        baseline['sections'][sec].update(matched=hits,unmatched=baseline['sections'][sec]['bytes']-hits)
    return dict(coverage=metrics,section_counts=baseline['sections'],unassigned_bytes=baseline['unassigned_bytes'],
               denominator_version=baseline['version'],source_attempts=len(rows),unmatched_attempts=len(rows)-len(exact),
               retained_instruction_bytes=0,retained_data_bytes=0,complete_game=False,full_image_rebuilt=False,
               emulator=False,provisional_compilation_units=True)

def compile_all(files,jobs):
    """Always invoke SNC afresh. Collect objects in the same order as serial builds."""
    assert 1<=jobs<=7
    items=sorted(files.items())
    if jobs==1:
        for path,profile in items:
            yield path,profile,compile_unit(path,profile)
        return
    # compile_unit already assigns every invocation its own TMP, TEMP and output.
    # No worker writes to the build directory or participates in the comparison.
    pending=os.environ.get('VCS_FIRST_AUDIT_PENDING')
    budget=Budget(jobs,.15,pending=Path(pending) if pending else None) if jobs>=3 else None
    def run(path,profile):
        with budget.slot() if budget else nullcontext():
            return compile_unit(path,profile)
    with budget or nullcontext(), ThreadPoolExecutor(max_workers=jobs) as pool:
        tasks=[pool.submit(run,path,profile) for path,profile in items]
        for (path,profile),task in zip(items,tasks,strict=True):
            yield path,profile,task.result()
    # Keep host timing out of the byte-comparison outputs.
    if budget:print('SNC CPU '+json.dumps(budget.summary(),separators=(',',':')),flush=True)

def build(dest,compare_to=None,jobs=3):
    dest.mkdir(parents=True,exist_ok=False)
    initial=pin_sources()
    tools=check_tools()
    ref=Reference()
    assert ref.inventory()['pins']==json.loads((OUT/'reference/layout.json').read_bytes())['pins']
    functions,gaps=census.build(ref)
    assert census.summarize(ref,functions,gaps)==json.loads((OUT/'reference/census.json').read_bytes())
    files,modules,symbols,decl=config()
    rows=[]
    accepted={}
    compiled={}
    history={}
    original_objects={}
    tables={}
    for p,profile,data in compile_all(files,jobs):
        key=p.parent.name
        unit=p.relative_to(SRC).as_posix()
        target=dest/'objects'/key/(p.stem+'.o')
        target.parent.mkdir(parents=True,exist_ok=True)
        target.write_bytes(data)
        name=target.relative_to(dest).as_posix()
        original_objects[name]=sha(data)
        copy=canonical_debug_copy(data)
        stable=dest/'stable'/key/(p.stem+'.o')
        stable.parent.mkdir(parents=True,exist_ok=True)
        stable.write_bytes(copy)
        history[unit]=dict(profile=profile,flags=PROFILES[profile],object=name,canonical_sha256=sha(copy))
        count=matches=0
        bodies,local_tables=jump_tables.extract(ref,Elf(data),unit,symbols,decl)
        assert not tables.keys()&local_tables.keys()
        tables.update(local_tables)
        for n,f in bodies.items():
            if n not in decl:continue
            assert decl[n]==key and n not in compiled,(p,n)
            pc=symbols[n]
            record=functions[pc]
            verdict=compare(ref,record,f,symbols)
            compiled[n]=f
            approved=n in modules[key]['symbolic_review']
            if approved:
                assert not re.search(r'(?:^|_)[fD]_[0-9a-fA-F]{6,8}|^m[0-9]+$',n)
            verdict.update(profile=profile,unit=unit,object=name,category=record['category'],
                           symbolic=bool(approved and verdict['exact']),canonical=f"{record['canonical']:08x}")
            rows.append(verdict)
            count+=1
            if verdict['exact']:
                assert pc not in accepted
                accepted[pc]=f
                matches+=1
        print(unit,profile,matches,'/',count,flush=True)
    assert set(compiled)==set(decl),(set(compiled)^set(decl))
    assert accepted
    assert pin_sources()==initial,'changed sources during build'
    rows.sort(key=lambda r:r['pc'])
    dump(dest/'functions.json',rows)
    dump(dest/'symbols.json',{name:f'{x:08x}' for name,x in symbols.items()})
    dump(dest/'objects.json',history)
    dump(dest/'raw-hashes.json',original_objects)
    dump(dest/'inputs.json',dict(sources=initial,toolchain=tools,pins=PIN))
    summary=metrics(ref,functions,gaps,rows)
    if tables:
        assert set(tables)=={x[6:] for x in symbols if x.startswith('cases_')}
        assert all(symbols[name] in accepted for name in tables), 'cannot credit a table with an unmatched owner'
        dump(dest/'tables.json',tables)
        summary['generated_switch_bytes']=sum(t['bytes'] for t in tables.values())
        summary['generated_switch_tables']=len(tables)
    # Compilation has drained. Both private linker processes recheck every
    # assigned instruction and target. The parent runs target-aware objdiff.
    summary['links'],summary['normalized']=complete(
        ref,accepted,symbols,dest,tables,'processes' if jobs>3 else 'serial')
    dump(dest/'summary.json',summary)
    print(summary['coverage']['all'])
    if compare_to:
        other=OUT/compare_to
        assert other.is_dir() and other.resolve().parent==OUT and other!=dest
        count,different,raw_changes,cpu=compare_outputs(other,dest,original_objects,12 if jobs>3 else 1)
        if cpu:print('READBACK CPU '+json.dumps(cpu,separators=(',',':')),flush=True)
        dump(dest/'reproduction.json',dict(other=compare_to,files=count,mismatches=different,
             original_object_timestamp_differences=raw_changes,compared_entire_executable=False))
        assert not different,different[:25]
        print('Reproduced',count,'stable artifacts. Raw debug timestamps changed in',len(raw_changes),'objects.')
    return summary

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('--compare',type=int)
    args.add_argument('--jobs',type=int,choices=range(1,8),default=3,
                      help='Isolated SNC workers. Every unit is recompiled in every build.')
    a=args.parse_args()
    assert 0<a.revision<100000
    dest=OUT/f'build-{a.revision:04d}'
    if dest.exists():raise FileExistsError(dest)
    try:build(dest,f'build-{a.compare:04d}' if a.compare else None,a.jobs)
    except BaseException:
        if dest.exists(): (dest/'failure.txt').write_text(traceback.format_exc(),encoding='utf-8')
        raise
