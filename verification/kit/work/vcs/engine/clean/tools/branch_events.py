"""C++ event selectors with individually owned range arguments.

When the compiler turns a switch into a chain of branches each case has
its own range. Equal constants on two separate calls do not imply aliasing.
"""
from dataclasses import replace
from event_cases import *
from genclone import write_or_check
from recipes import PRELUDE
import argparse

# Event operand, any exclusive-bound correction, and its own selector call.
# Equal event indices or two paths sharing a call are not supported.
FORMS={
    0x08850180:((12,0,19),(10,0,28),(8,0,36),(4,0,44)),
    0x0885025c:((10,0,17),(8,0,26),(4,0,34)),
    0x08853fac:((8,0,15),(25,0,32)),
    0x08858154:((8,0,18),(11,0,38),(23,0,30)),
    0x08858218:((8,0,15),(25,-1,32)),
    0x08858b18:((4,0,12),)
}
OLD=0x08850180

def spec(b,form):
    require(not b.issues,'unsupported control')
    calls=[x for x in b.variables if x.role=='call']
    fallback=[x for x in calls if x.value in FALLBACKS]
    require(len(fallback)==1 and len(calls)==len(form)+1,'fallback count')
    require(sorted(c for _,_,c in form)==[x.index for x in calls if x.value==CHOOSER],
            'missing call or unexpected target')
    addresses=[x for x in b.variables if x.role=='address']
    require(len(addresses)==2 and all(x.value==MANAGER for x in addresses) and
            [x.kind for x in addresses]==[5,6],'manager pointer')
    fields={220:(15,24,32,40),180:(13,22,30),152:(11,28),196:(13,26),92:(8,)}
    require(b.size in fields and all(b.at(i).role=='signed' and b.at(i).value==0x6bc
            for i in fields[b.size]),'previous selection field')
    cases=[];roles={}
    for i,(cmp,adjust,c) in enumerate(form):
        key=b.at(cmp).value+adjust
        start,length=b.at(c-1),b.at(c+1)
        require(0<key<65536 and (not cases or cases[-1][0]<key),'non-unique or unordered case')
        require(start.role==length.role=='unsigned' and 0<length.value<=255,'selector range')
        require(b.at(c).value==CHOOSER and b.at(c).kind==4,'selector call')
        for idx,role in ((cmp,'event'),(c-1,'rangeStart'),(c+1,'rangeCount')):
            require(idx not in roles and not b.at(idx).kind,'shared or relocated literal')
            roles[idx]=role+str(i)
        cases.append([key,start.value,length.value])
    if len(cases)==2:require(b.at(4).value==cases[0][0]+1,'case upper bound')
    if b.size==196:require(b.at(4).value==cases[1][0]+1 and cases[1][0]==cases[0][0]+1,'adjacent cases')
    typed=replace(b,variables=tuple(replace(x,role=roles[x.index]) if x.index in roles else x for x in b.variables))
    return typed,cases,fallback[0].value,roles

def render_body(pc,cases,fallback):
    name='selectVariant_'+hx(pc)
    lines=['U '+name+'(void*,EventObject* item,Half event){','    U result;','    switch(event){']
    for key,start,count in cases:
        lines.append('        case %d: chooseVariant_088c95d8(&selection_08bc9160,&result,&item->previous,%d,%d); break;'%(key,start,count))
    lines+=['        default: return defaultVariant_'+hx(fallback)+'(&selection_08bc9160,item,event);',
            '    }','    return result;','}']
    return name,'\n'.join(lines)

def infer(a,b,form):
    x,_,fa,roles=spec(a,form)
    y,cases,fb,other=spec(b,form)
    require(fa==fb and roles==other,'different fallback or argument identity')
    changes=unify(x,y)
    for left,right in zip(a.variables,b.variables):
        if left.index not in roles:require(left==right,'fixed operand or target')
    return changes,cases,fb

def generate(n,mode,unit,write=False):
    inv=Inventory(n,256)
    seeds=mode=='seeds'
    owners={int(v,16) for p in (ROOT/'src').glob('*/unit.json') if p.parent.name!=unit
            for v in read(p)['functions'].values()}
    mappings={};refusals={};bodies=[];entries=[]
    aliases=dict(selection_08bc9160=hx(MANAGER),chooseVariant_088c95d8=hx(CHOOSER))
    for p in FALLBACKS:aliases['defaultVariant_'+hx(p)]=hx(p)
    for anchor,form in FORMS.items():
        a=inv.bodies[anchor]
        if seeds:
            if anchor==OLD:continue
            members=[anchor]
        else:
            _,cases,fallback,_=spec(a,form)
            name,body=render_body(anchor,cases,fallback)
            r=inv.checked[anchor]
            require(r['name']==name and r['profile']=='gp','exemplar not verified')
            path='src/'+r['unit']
            original=OUT/'source-snapshots'/f'build-{n:04d}'/path
            pins=read(OUT/f'build-{n:04d}/inputs.json')['sources']
            require(filehash(original)==pins[path]==filehash(ROOT/path)
                    and original.read_text().count(body)==1,'source differs')
            members=[pc for pc in inv.groups[a.key] if inv.pending(pc)]
        for pc in members:
            b=inv.bodies[pc]
            try:
                require(pc not in owners,'occupied')
                changes,cases,fallback=infer(a,b,form)
                name,body=render_body(pc,cases,fallback)
                require(name not in mappings,'two exemplars')
            except Reject as err:
                refusals[hx(pc)]=str(err)
                continue
            bodies.append(body)
            mappings[name]=hx(pc)
            entries.append(dict(template='event'+str(len(cases)),pc=hx(pc),entry=name,family=b.key,
                exemplar=hx(anchor),cases=cases,fallback=hx(fallback),bytes=b.size,
                operands=changes,source_sha256=sha(body.encode())))
    require(len(entries)>0,'no branch selectors')
    cfg=dict(functions=mappings,imports=aliases,profiles={'selectors.cpp':'gp'},symbolic_review=[],
             evidence='clean-match-r1/families/'+unit+'-plan.json')
    docs={'selectors.cpp':PRELUDE+BINDINGS+'\n'+'\n\n'.join(bodies)+'\n}\n',
          'unit.json':json.dumps(cfg,indent=2,sort_keys=True)+'\n'}
    plan=dict(role=mode,input_revision=n,source_unit=unit,stock=PIN['prx'],entries=entries,rejected=refusals,
        functions=len(mappings),bytes=sum(r['bytes'] for r in entries),
        source_keys={k:sha(s.encode()) for k,s in docs.items()})
    write_or_check(unit,docs,plan,write)
    return plan

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    assert a.unit.isalnum() and a.unit.startswith(a.mode)
    generate(a.revision,a.mode,a.unit,a.write)
