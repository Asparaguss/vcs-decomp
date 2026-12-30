"""C++ switch families backed by checked, per-event table entries.

No general indirect jumps are accepted here. A stock case must identify one
block and each nondefault block must have a unique event number. Constants
are typed by (event, range start or length), never by a text search.
"""
from families import *
from genclone import write_or_check
from recipes import PRELUDE
import jump_tables

# First independently compiled source for each observed pattern of cases.
EXAMPLES=(0x08850310,0x08859e54,0x08853b98,0x08854044,0x08854a1c,
          0x088564d0,0x08857bb8,0x08859ff4,0x088515cc,0x08852de4,0x08859ad4)
CHOOSER=0x088c95d8
MANAGER=0x08bc9160
FALLBACKS={0x088c9640,0x088c971c}
BINDINGS="""extern Manager selection_08bc9160;
void chooseVariant_088c95d8(Manager*,U*,U*,U,U);
U defaultVariant_088c9640(Manager*,EventObject*,Half);
U defaultVariant_088c971c(Manager*,EventObject*,Half);
"""

def table_keys(ref,pc,b,rows):
    require(b.issues==('indirect transfer',),'different control flow')
    require(b.size in (320,352,384,416,448),'unsupported event dispatch extent')
    require(b.at(4).value==MANAGER and b.at(8).value==MANAGER,'selection manager')
    require(b.at(10).role=='address' and b.at(10).segment==0 and b.at(10).mate==12,'jump table')
    table=b.at(10).value-BASE
    first=-b.at(3).value
    count=b.at(5).value
    require(0<first<65536 and 1<count<128,'event bounds')
    section=ref.byname['.rodata']
    start=table-section.addr
    require(0<=start and start+4*count<=section.size,'table section')
    data=ref.data(section.name)
    selected={}
    skip=b.size-32
    for j in range(count):
        require(rows.get(table+j*4)==2,'data relocation')
        delta=word(data,start+4*j)+BASE-pc
        require(0<=delta<b.size and delta%4==0,'table entry outside owner')
        if delta==skip:continue
        require(delta not in selected,'two events have a shared block')
        selected[delta]=first+j
    calls=[x for x in b.variables if x.role=='call']
    require(calls[-1].value in FALLBACKS and calls[-1].index==b.size//4-5,'fallback')
    require(all(x.value==CHOOSER for x in calls[:-1]),'selector')
    starts=[(x.index-4)*4 for x in calls[:-1]]
    require(sorted(selected)==starts and len(starts)==(b.size-96)//32,'selector block alignment')
    cases=[]
    for call,delta in zip(calls[:-1],starts):
        i=call.index
        base=b.at(i-1);span=b.at(i+1)
        require(b.at(i-4).value==0x6bc,'cache field')
        require(base.role=='unsigned' and span.role=='unsigned' and 0<span.value<256,'range')
        cases.append((selected[delta],base.value,span.value))
    return dict(cases=cases,address=table+BASE,first=first,count=count,fallback=calls[-1].value)

def render(pc,spec):
    name='selectByEvent_'+hx(pc)
    lines=['U '+name+'(void*,EventObject* item,Half event){',
           '    U result;', '    switch(event){']
    for key,first,count in spec['cases']:
        lines.append('        case %d: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,%d,%d); break;'%(key,first,count))
    lines+=['        default: return defaultVariant_'+hx(spec['fallback'])+'(&selection_08bc9160,item,event);',
            '    }','    return result;','}']
    return name,'\n'.join(lines)

def typed(b,spec):
    # The table provides an unambiguous owner of each literal pair.
    # Preserve the shape and the exact code-level relocation metadata.
    from dataclasses import replace
    slots={}
    calls=[o for o in b.variables if o.role=='call']
    for (key,_,_),op in zip(spec['cases'],calls):
        slots[op.index-1]=f'first_{key}'
        slots[op.index+1]=f'count_{key}'
    return replace(b,issues=(),variables=tuple(replace(x,role=slots.get(x.index,x.role)) for x in b.variables))

def family(inv,pc,rows):
    b=inv.bodies[pc]
    spec=table_keys(inv.ref,pc,b,rows)
    key=(b.key,spec['first'],spec['count'],tuple(k for k,_,_ in spec['cases']))
    return key,spec

def generate(n,mode,unit,write):
    inv=Inventory(n,512)
    seeds=mode=='seeds'
    mappings={}
    manifest=[]
    aliases=dict(selection_08bc9160=hx(MANAGER),chooseVariant_088c95d8=hx(CHOOSER))
    for p in FALLBACKS:aliases['defaultVariant_'+hx(p)]=hx(p)
    rows=dict(inv.ref.rel['.rodata'])
    rules={}
    for pc in EXAMPLES:
        key,spec=family(inv,pc,rows)
        assert key not in rules
        rules[key]=(pc,spec)
    bodies=[];refused={}
    for pc in sorted(inv.bodies):
        b=inv.bodies[pc]
        if pc not in EXAMPLES and (seeds or not inv.pending(pc)):continue
        if not seeds and pc in EXAMPLES:continue
        if b.key not in {k[0] for k in rules}:continue
        try:
            key,spec=family(inv,pc,rows)
            require(key in rules,'unreviewed table shape')
            anchor,example=rules[key]
            if not seeds:
                require(anchor in inv.checked,'unverified selector')
                original=inv.checked[anchor]
                pinned=OUT/f'source-snapshots/build-{n:04d}'/'src'/original['unit']
                entry,text=render(anchor,example)
                require(original['name']==entry and original['profile']=='gp','wrong exemplar')
                require(filehash(pinned)==read(OUT/f'build-{n:04d}/inputs.json')['sources']['src/'+original['unit']]
                        and pinned.read_text().count(text)==1,'changed selector source')
            changes=unify(typed(inv.bodies[anchor],example),typed(b,spec))
            allowed={x.label() for x in typed(b,spec).variables if x.role.startswith(('first_','count_')) or
                      x.index in (10,12,b.size//4-5)}
            require(set(changes)<=allowed,'unmapped event operand')
        except Reject as err:
            refused[hx(pc)]=str(err)
            continue
        name,body=render(pc,spec)
        mappings[name]=hx(pc)
        alias=jump_tables.symbol_for(name)
        aliases[alias]=hx(spec['address'])
        bodies.append(body)
        manifest.append(dict(entry=name,pc=hx(pc),exemplar=hx(anchor),cases=spec['cases'],
                family=b.key,bytes=b.size,address=hx(spec['address']),rows=spec['count'],
                substitution=changes,source_sha256=sha(body.encode())))
    assert bodies
    cfg=dict(functions=mappings,imports=aliases,profiles={'selectors.cpp':'gp'},symbolic_review=[],
             evidence='clean-match-r1/families/'+unit+'-plan.json')
    docs={'selectors.cpp':PRELUDE+BINDINGS+'\n'+'\n\n'.join(bodies)+'\n}\n',
          'unit.json':json.dumps(cfg,indent=2,sort_keys=True)+'\n'}
    plan=dict(role=mode,input_revision=n,source_unit=unit,stock=PIN['prx'],entries=manifest,rejected=refused,
              functions=len(manifest),bytes=sum(r['bytes'] for r in manifest),
              source_keys={k:sha(s.encode()) for k,s in docs.items()})
    dest=ROOT/'src'/unit
    if write:dest.mkdir(exist_ok=False)
    for k,data in docs.items():
        path=dest/k
        if write:
            with path.open('x',encoding='utf-8',newline='\n') as f:f.write(data)
        assert path.read_text()==data
    dst=ROOT_FAMILY/(unit+'-plan.json')
    if write:dump(dst,plan)
    else:assert read(dst)==json.loads(json.dumps(plan))
    print(unit,len(manifest),'functions',plan['bytes'],'code bytes',sum(4*r['rows'] for r in manifest),'table bytes',refused)

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    assert a.unit.replace('_','').isalnum() and a.unit.startswith(a.mode)
    generate(a.revision,a.mode,a.unit,a.write)
