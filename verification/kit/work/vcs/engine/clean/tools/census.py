"""Measure every executable byte. No pc+line_count coverage assumptions."""
from __future__ import annotations
from reference import *
import ast, csv, io, itertools, bisect
from collections import defaultdict

CONFIG=ROOT/'config'
OWNERS=CONFIG/'owners.json'
SOURCE=WORK/'work/vcs/engine/reconstructed/Engine/catalog.py'
STARTING_EVIDENCE='da1b411b9f967b46e50f3feefffcf7b85dcf40d305ec675edc5fc1b91bf862dd'
SUPPORT={'file_services','read_selection','read_worker','tickets','registry_growth','geometry_owners'}
def freeze():
    # Keep an explicit versioned snapshot so later port work cannot reclassify
    # a function silently. A listed interior site only anchors its own row
    # if it is also a proved routine entry.
    assert filehash(SOURCE)==STARTING_EVIDENCE
    module=ast.parse(SOURCE.read_text(encoding='utf-8'))
    modules=ast.literal_eval(next(t.value for t in module.body if isinstance(t,ast.Assign) and t.targets[0].id=='MODULES'))
    owners={}
    for path,topic,sites,_,purpose in modules:
        if path.split('/')[0] in ('Memory','Core') or Path(path).stem in SUPPORT:
            category='support'
        else:
            category='game'
        owners[path]=dict(section=category,subject=topic,why=purpose,sites=sites.split(),
                          sha256=filehash(SOURCE.parent/path))
    dump(OWNERS,dict(source_sha256=STARTING_EVIDENCE,modules=owners))

def classes():
    obj=json.loads(OWNERS.read_bytes())
    assert obj['source_sha256']==STARTING_EVIDENCE
    assigned=defaultdict(list)
    for path,item in obj['modules'].items():
        for key in item['sites']:
            assigned[int(key,16)].append((item['section'],path))
    result={}
    for pc,evidence in assigned.items():
        categories={e[0] for e in evidence}
        category=next(iter(categories)) if len(categories)==1 else 'unknown'
        result[pc]=(category,sorted({p for _,p in evidence}))
    return result

def intervals(pcs):
    output=[]
    for pc in sorted(pcs):
        if output and output[-1][1]==pc:
            output[-1][1]+=4
        else:
            output.append([pc,pc+4])
    return output

def askey(raw,fixes):
    return sha(raw+b''.join(struct.pack('<II',i,t) for i,t in fixes))

def build(ref):
    marked=classes()
    end=BASE+len(ref.text)
    stubs={}
    for s in ref.exec[1:]:
        assert s.name.startswith('.sceStub.text.') and s.size%8==0
        assert ref.data(s.name)==struct.pack('<II',0x03e00008,0)*(s.size//8)
        for i in range(0,s.size,8):
            stubs[BASE+s.addr+i]=s.name
    assert len(stubs)==242
    occupied=bytearray(len(ref.text)//4)
    functions={}
    stub_labels=set()
    seen=set()
    spans=OUT/'audit/addresses.json'
    assert filehash(spans)=='9754252ff9f9f37979946d9e87de5ac60d9252a80d86bb051c82edc7cd9e1379'
    for key,parts in json.loads(spans.read_bytes()).items():
        pc=int(key,16)
        entries=[i for a,b in parts for i in range(a,b,4)]
        assert pc not in seen and entries
        seen.add(pc)
        if pc>=end:
            assert pc in stubs and entries==[pc,pc+4]
            stub_labels.add(pc)
            continue
        pieces=intervals(entries)
        assert all(BASE<=a<b<=end and not (a|b)&3 for a,b in pieces)
        for a,b in pieces:
            i,j=(a-BASE)//4,(b-BASE)//4
            assert not any(occupied[i:j]),('overlap',hex(pc),hex(a))
            occupied[i:j]=b'\1'*(j-i)
        category,evidence=marked.get(pc,('unknown',[]))
        linear=len(pieces)==1 and pc==pieces[0][0]
        if linear:
            off=pc-BASE
            size=pieces[0][1]-pc
            tag=askey(ref.text[off:off+size],[(i-off,ref.fixes[i]) for i in range(off,off+size,4) if i in ref.fixes])
        else:
            tag='unresolved-'+format(pc,'08x')
        functions[pc]=dict(pc=pc,segments=pieces,bytes=len(entries)*4,linear=linear,section='.text',
                           identity=tag,category=category,evidence=evidence)
    assert len(functions)==10036 and len(stub_labels)==219
    gaps=intervals(BASE+4*i for i,t in enumerate(occupied) if not t)
    assert len(gaps)==425 and len(occupied)-sum(occupied)==3959
    for pc,name in stubs.items():
        # Identical code but distinct import slots. The import identity is
        # its library and ordinal, so stub entries are never a game copy.
        functions[pc]=dict(pc=pc,segments=[[pc,pc+8]],bytes=8,linear=True,section=name,identity=f'import-{pc:08x}',
                           category='library',evidence=[name],catalogued=pc in stub_labels)
    assert len(seen)==10255
    # Deduplicate only complete, continuous, byte-identical bodies with the
    # same relocation sites, kinds, source and destination segments. The
    # raw bytes retain original addends. Keep physical spans independently.
    groups=defaultdict(list)
    for pc,f in functions.items(): groups[(f['category'],f['identity'])].append(pc)
    for members in groups.values():
        for pc in members: functions[pc]['canonical']=min(members)
    assert sum(f['bytes'] for f in functions.values())+sum(b-a for a,b in gaps)==sum(s.size for s in ref.exec)
    return functions,gaps

def summarize(ref,functions,gaps):
    sections={}
    for section in ref.exec:
        group=[v for v in functions.values() if v['section']==section.name]
        catalogued=sum(v['bytes'] for v in group if v.get('catalogued',True))
        assigned=sum(v['bytes'] for v in group)
        sections[section.name]=dict(bytes=section.size,catalogued=catalogued,uncatalogued=section.size-catalogued,
            unassigned=section.size-assigned,entries=len(group),matched=0,unmatched=section.size)
    classes={}
    for key in ('game','library','support','unknown'):
        rows=[f for f in functions.values() if f['category']==key]
        unique=[f for f in rows if f['canonical']==f['pc']]
        classes[key]=dict(entries=len(rows),mapped_bytes=sum(f['bytes'] for f in rows),
               unique_entries=len(unique),unique_bytes=sum(f['bytes'] for f in unique),
               unresolved_layout=sum(f['bytes'] for f in rows if not f['linear']))
    miss=sum(b-a for a,b in gaps)
    return dict(sections=sections,classification=classes,unassigned_bytes=miss,unassigned_runs=len(gaps),
                catalogue_sha256=PIN['catalogue'],owners_sha256=filehash(OWNERS),
                executable_bytes=sum(v['bytes'] for v in sections.values()),
                unresolved_entries=sum(not f['linear'] for f in functions.values()),
                grade='Static denominator before source comparison',version=1)

def write_static(ref):
    functions,gaps=build(ref)
    report=summarize(ref,functions,gaps)
    dest=OUT/'reference'
    dump(dest/'census.json',report)
    for name,rows in [
        ('functions',([f'{p:08x}',f['section'],f['category'],f['bytes'],f['linear'],f"{f['canonical']:08x}",
             f.get('catalogued',True),' '.join(f'{a:08x}-{b:08x}' for a,b in f['segments']),' '.join(f['evidence'])]
             for p,f in sorted(functions.items()))),
        ('unassigned',([f'{a:08x}',f'{b:08x}',b-a,sha(ref.text[a-BASE:b-BASE])] for a,b in gaps))
    ]:
        sio=io.StringIO()
        out=csv.writer(sio,lineterminator='\n')
        out.writerow(['pc','section','category','bytes','contiguous_from_entry','canonical','catalogued','ranges','evidence']
                     if name=='functions' else ['start','end_exclusive','bytes','sha256'])
        out.writerows(rows)
        path=dest/(name+'.csv')
        data=sio.getvalue().encode()
        if path.exists():assert path.read_bytes()==data
        else:
            with path.open('xb') as f:f.write(data)
    print(json.dumps(report['classification']))
    print('unresolved entries',report['unresolved_entries'],'unassigned bytes',report['unassigned_bytes'])
    return functions,gaps

if __name__=='__main__':
    import sys
    if sys.argv[1:]==['--freeze']:freeze()
    else:assert not sys.argv[1:]
    write_static(Reference())
