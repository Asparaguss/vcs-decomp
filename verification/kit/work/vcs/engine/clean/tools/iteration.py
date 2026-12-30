"""Fast local preflight. It cannot create a build, audit, or publishable result.

Only previously audited objects with the same toolchain, flags and entire
quoted include closure can be reused here. Compare every declaration and
binding from scratch. build.py's two qualification runs remain uncached.
"""
from families import *
from pathlib import PurePosixPath
import build,census,jump_tables,re,time,traceback,statistics

class Untracked(Exception):pass

def direct(unit,source):
    if any(v in source for v in ('__DATE__','__TIME__','__TIMESTAMP__','__has_include','??/','\\\n','%:')):
        raise Untracked(unit)
    deps=set()
    for line in source.splitlines():
        if '#' not in line:continue
        if not re.match(r'\s*#\s*(?:if(?:n?def)?|else|elif|endif|define|undef|pragma)\b',line):
            m=re.fullmatch(r'\s*#\s*include\s*"([\w./-]+)"\s*',line)
            if not m:raise Untracked(line)
            fields=list(PurePosixPath(unit).parent.parts)
            for part in PurePosixPath(m[1]).parts:
                if part=='..':
                    if len(fields)<2:raise Untracked(line)
                    fields.pop()
                elif not re.fullmatch(r'[\w.-]+',part):raise Untracked(line)
                else:fields.append(part)
            deps.add('/'.join(fields))
    return deps

def closure(unit,cache,pins):
    seen=set();todo=[unit]
    while todo:
        key=todo.pop()
        if key in seen:continue
        seen.add(key)
        if key not in pins:raise Untracked(key)
        if key not in cache:
            path=ROOT/key
            if not path.resolve().is_relative_to(build.SRC):raise Untracked(key)
            text=path.read_text(encoding='utf-8')
            cache[key]=direct(key,text)
        todo.extend(cache[key]-seen)
    return sorted(seen)

def reason(unit,profile,old,prior,now,cache):
    if unit not in old:return 'new'
    previous=old[unit]
    if previous['profile']!=profile or previous['flags']!=list(PROFILES[profile]):return 'options'
    try:keys=closure('src/'+unit,cache,now)
    except Untracked:return 'untracked'
    edits=[p for p in keys if prior.get(p)!=now[p]]
    return 'source' if 'src/'+unit in edits else 'header' if edits else 'reuse'

def controls():
    k='example/u.cpp';p='src/'+k
    manifest={k:dict(profile='gp',flags=list(PROFILES['gp']))}
    files={p:'#include "../v/h.hpp"','src/v/h.hpp':'#include "next.hpp"','src/v/next.hpp':'#pragma once'}
    graph={n:direct(n,v) for n,v in files.items()}
    def r(before,after=files,profile='gp'):return reason(k,profile,manifest,before,after,graph)
    assert r(files)=='reuse'
    assert r(files,profile='gp16')=='options'
    assert r({},files)=='source'
    assert r({**files,'src/v/h.hpp':'other'})=='header'
    assert r({**files,'src/v/next.hpp':'other'})=='header'
    assert r(files,{p:files[p]})=='untracked'
    for text in ('#include <sys.h>','#include HEADER','#include "../../../escape"','#include "/root"',
                 '# include "a" /*ambiguous*/','#inc\\\nlude "file"','__TIME__','%:include "header"'):
        try:direct(p,text)
        except Untracked:pass
        else:raise AssertionError(text)
    return 14

def scan(n,dest,cold=False,expected=None):
    begin=time.perf_counter()
    verified(n)
    past=OUT/f'build-{n:04d}'
    baseline=read(past/'inputs.json')
    old=read(past/'objects.json');pins=read(past/'raw-hashes.json')
    now=build.pin_sources()
    assert baseline['toolchain']==check_tools() and baseline['pins']==PIN
    files,modules,symbols,decl=build.config()
    ref=Reference()
    functions,_=census.build(ref)
    cache={};causes={};selected={};keep={}
    for path,profile in sorted(files.items()):
        u=path.relative_to(build.SRC).as_posix()
        why='cold' if cold else reason(u,profile,old,baseline['sources'],now,cache)
        causes[u]=why
        if why!='reuse':selected[path]=profile
        else:
            obj=old[u]['object']
            assert obj=='objects/'+u[:-4]+'.o' and (past/obj).resolve().is_relative_to(past)
            raw=(past/obj).read_bytes()
            assert sha(raw)==pins[obj] and sha(canonical_debug_copy(raw))==old[u]['canonical_sha256']
            keep[u]=raw
    before=time.perf_counter()
    for path,profile,data in build.compile_all(selected,3):
        unit=path.relative_to(build.SRC).as_posix()
        q=dest/'objects'/path.parent.name/(path.stem+'.o')
        q.parent.mkdir(parents=True,exist_ok=True)
        with q.open('xb') as f:f.write(data)
        keep[unit]=data
    compiled=time.perf_counter()
    rows=[];tables={};seen=set();canonical={}
    for path,profile in sorted(files.items()):
        key=path.parent.name;u=path.relative_to(build.SRC).as_posix()
        data=keep[u];canonical[u]=sha(canonical_debug_copy(data))
        funcs,extras=jump_tables.extract(ref,Elf(data),u,symbols,decl)
        assert not extras.keys()&tables.keys()
        tables.update(extras)
        for name,f in funcs.items():
            if name not in decl:continue
            assert decl[name]==key and name not in seen
            seen.add(name)
            pc=symbols[name];entry=functions[pc]
            r=compare(ref,entry,f,symbols)
            r.update(profile=profile,unit=u,object='objects/'+u[:-4]+'.o',category=entry['category'],
                     symbolic=name in modules[key]['symbolic_review'] and r['exact'],canonical=hx(entry['canonical']))
            rows.append(r)
    assert seen==decl.keys() and now==build.pin_sources()
    rows.sort(key=lambda x:x['pc'])
    prior_rows={x['pc']:x for x in read(past/'functions.json') if x['exact']}
    current={x['pc']:x for x in rows if x['exact']}
    assert all(symbols[name] in {int(pc,16) for pc in current} for name in tables)
    comparison=None
    for key,body in [('functions',rows),('tables',tables),('objects',canonical)]:dump(dest/(key+'.json'),body)
    if expected is not None:
        verified(expected)
        full=OUT/f'build-{expected:04d}'
        comparison=dict(functions=filehash(dest/'functions.json')==filehash(full/'functions.json'),
                        tables=filehash(dest/'tables.json')==filehash(full/'tables.json'),
                        stable=canonical=={k:v['canonical_sha256'] for k,v in read(full/'objects.json').items()})
        assert all(comparison.values()),comparison
    finish=time.perf_counter()
    summary=dict(baseline=n,comparison=expected,agreement=comparison,scope='Iteration only. No link, objdiff, audit or acceptance.',
                 jobs=3,cold=cold,selected=len(selected),units=len(files),exact=len(current),attempts=len(rows),
                 added=sorted(current.keys()-prior_rows.keys()),lost=sorted(prior_rows.keys()-current.keys()),
                 timing=dict(inputs=before-begin,compile=compiled-before,check=finish-compiled,total=finish-begin),
                 reasons=causes,controls=controls(),hashes={k:filehash(dest/(k+'.json')) for k in ('functions','objects','tables')},
                 audit=filehash(OUT/'audit'/f'v2-build-{n:04d}.json'),script=filehash(Path(__file__)))
    dump(dest/'report.json',summary)
    print(n,dict(Counter(causes.values())),len(current),'preflight exact,',len(summary['lost']),'lost',
          round(finish-begin,3),'seconds',comparison,flush=True)
    return summary

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('baseline',type=int)
    args.add_argument('trial')
    args.add_argument('--expect',type=int)
    args.add_argument('--cold',action='store_true')
    args.add_argument('--benchmark',action='store_true')
    a=args.parse_args()
    assert re.fullmatch(r'[a-z0-9-]+',a.trial)
    root=OUT/'iteration'/a.trial
    root.mkdir(exist_ok=False,parents=True)
    try:
        if a.benchmark:
            assert a.expect is not None
            runs=[]
            for number,cold in enumerate([False,True,True,False,False,True],1):
                runs.append(scan(a.baseline,root/str(number),cold,a.expect))
            assert all(x['hashes']==runs[0]['hashes'] for x in runs)
            medians={k:statistics.median(x['timing']['total'] for x in runs if x['cold']==v)
                     for k,v in [('all',True),('incremental',False)]}
            medians['ratio']=medians['all']/medians['incremental']
            dump(root/'benchmark.json',dict(seconds=medians,runs=[x['timing'] for x in runs],cohort=a.expect,baseline=a.baseline))
            print(medians)
        else:scan(a.baseline,root,a.cold,a.expect)
    except Exception:
        (root/'rejection.txt').write_text(traceback.format_exc(),encoding='utf-8')
        raise
