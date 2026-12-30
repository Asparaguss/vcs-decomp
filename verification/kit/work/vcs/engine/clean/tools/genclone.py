"""Materialize declared templates. No free-form number or token substitution."""
from families import *
from recipes import recipes,PRELUDE
import re,sys
TOKEN=re.compile(r'@([a-zA-Z_]\w*)')

def value_map(rule,b):
    # All replacements are tied to an operand role and a single source slot.
    # This never edits a comment, guessed name, literal, code word or register.
    params={'name':rule.stem+'_'+hx(b.pc),'type':'Record_'+hx(b.pc)}
    externals={}
    consumed=set();objects=set()
    for key,(index,role,name,decl) in rule.bindings.items():
        op=b.at(index)
        require(op.role==role,'role '+key)
        consumed.add(index)
        if name:
            require(role in ('call','address','gp'),'invalid symbol target')
            symbol=name+'_'+hx(op.value)
            record=(decl.replace('@',symbol)+';',hx(op.value))
            require(externals.setdefault(symbol,record)==record,'conflicting declarations')
            objects.add((op.domain(),op.value))
            params[key]=symbol
            if op.mate>=0:consumed.add(op.mate)
        else:
            require(isinstance(decl,int) and decl>0 and op.value%decl==0,'field scale')
            require(op.value>=0,'negative field or immediate')
            if key in ('member','size','stride','na','nb','nc','nd'):require(op.value>0,'empty size')
            params[key]=str(op.value//decl)
    for op in b.variables:
        if (op.domain(),op.value) in objects:consumed.add(op.index)
    for dest,relation,key in rule.derived:
        # A second field access or negative mask is constrained by its
        # source operand. Neither position can vary independently.
        original=b.at(rule.bindings[key][0])
        target=b.at(dest)
        require(dest not in consumed and not target.kind,'overlapping derived slot')
        if relation=='same':
            require(target.role==original.role and target.value==original.value,'repeated field mismatch')
        elif relation=='complement':
            require(original.role=='unsigned' and target.role=='signed' and
                    target.value==~original.value,'complement mismatch')
        else:raise Reject('unknown operand relation')
        consumed.add(dest)
    require(set(TOKEN.findall(rule.text))==set(params)-({'type'} if '@type' not in rule.text else set()),
            'template field mismatch')
    body=TOKEN.sub(lambda m:params[m[1]],rule.text.strip())
    return body,params,externals,consumed

def generate(rule,a,b):
    changes=unify(a,b)
    exemplar,original,_,slots=value_map(rule,a)
    source,values,externals,used=value_map(rule,b)
    require(used==slots,'operand consumption')
    for x,y in zip(a.variables,b.variables):
        if x.value!=y.value:require(x.index in used,'unrepresented change at '+x.label())
    delta={k:[original[k],v] for k,v in values.items() if k not in ('name','type') and v!=original[k]}
    require(all(v[0]!=v[1] for v in delta.values()),'no change')
    return dict(pc=hx(b.pc),entry=values['name'],template=rule.stem,exemplar=hx(a.pc),
        exemplar_sha256=sha(exemplar.encode()),source_sha256=sha(source.encode()),family=a.key,
        substitution=delta,operands=changes),source,externals

def check_seed(inv,n,rule,exemplar,body,root=ROOT):
    row=inv.checked[exemplar.pc]
    require(row['name']==rule.stem+'_'+hx(exemplar.pc) and row['profile']==rule.profile,
            'exemplar was not independently verified under this profile')
    path='src/'+row['unit']
    pinned=OUT/'source-snapshots'/f'build-{n:04d}'/path
    require(filehash(pinned)==read(OUT/f'build-{n:04d}/inputs.json')['sources'][path],'archived seed digest')
    require(pinned.read_text(encoding='utf-8').count(body)==1,'seed text or recipe differs')
    require((root/path).read_bytes()==pinned.read_bytes(),'current seed differs from confirmed source')

def check_callee(inv,rule,body):
    if rule.stem=='applyPair':
        # A wrapper saving a0 between two calls gives no evidence that
        # its first callee accepts exactly two arguments, or its second
        # produces a value. None of the reviewed pairs fits both roles.
        raise Reject('two-call wrapper needs independent argument and return review')
    if rule.stem in ('forward','dispatchAndClear'):
        call=body.at(rule.bindings['action'][0])
        require(call.value not in (0x08af447c,0x08aff4b4,0x08a7fc34,0x08ad3bf0,0x08969514),
                'known zero, one or two argument service')
    if rule.stem=='destroyObject':
        call=body.at(rule.bindings['finish'][0])
        require(call.value!=0x08af44d0,'sprite teardown requires typed texture storage')
    if rule.stem=='callWithObject':
        call=body.at(rule.bindings['action'][0])
        require(call.value not in (0x08b6b74c,0x08b6b970,0x08945070),
                'typed draw queue operation has no integer return')
    if rule.stem=='createInArena':
        call=body.at(rule.bindings['init'][0])
        require(call.value!=0x08964ff4,'record factory needs typed initialization')
    if rule.stem=='initialize':
        call=body.at(rule.bindings['init'][0])
        require(call.value not in (0x089452d0,0x089452e0),
                'callee consumes a second argument for the level flags')
        target=inv.checked.get(call.value)
        require(not (target and target['name']=='releaseLevel'),
                'callee releases the object')
    # GP + one forwarded register describes both a release and a handle
    # converter. Require an independently classified destination for releases.
    if rule.stem=='returnToPool':
        call=body.at(rule.bindings['release'][0])
        target=inv.checked.get(call.value)
        require(call.role=='call' and target and target['name']=='releasePoolEntry_'+hx(call.value),
                'callee is not a verified pool release')

def build_candidates(inv,role,rules,unit,origin,results=False,prelude=PRELUDE,root=ROOT):
    require(role in ('seeds','clones'),'mode')
    entries={};files={};imports={};provenance=[];rejected={}
    groups=defaultdict(list);declarations=defaultdict(dict);seen=set()
    for rule in rules:
        if root==ROOT and rule.stem=='applyPair':
            rejected[hx(rule.pc)]='retired generic wrapper signature'
            continue
        a=inv.bodies[rule.pc]
        seed,exemplar,_=generate(rule,a,a)
        if role=='seeds':
            require(a.pc not in inv.checked,'already exact')
            targets=[a.pc]
        else:
            if a.pc not in inv.checked:
                rejected[hx(a.pc)]='unverified exemplar'
                continue
            check_seed(inv,inv.revision,rule,a,exemplar,root)
            targets=[p for p in inv.groups[a.key] if inv.pending(p)]
        fname=rule.group+'_'+rule.profile+'.cpp'
        for pc in targets:
            if pc in seen:continue
            b=inv.bodies[pc]
            try:
                require(pc not in origin,'another source owns the entry')
                if role=='clones' and root==ROOT:check_callee(inv,rule,b)
                item,body,ext=generate(rule,a,b)
                for name,(decl,addr) in ext.items():
                    require(name not in imports or imports[name]==addr,'inconsistent address')
                    require(declarations[fname].get(name,decl)==decl,'inconsistent symbol type')
            except Reject as err:
                rejected[hx(pc)]=str(err)
                continue
            for name,(decl,addr) in ext.items():
                imports[name]=addr
                declarations[fname][name]=decl
            groups[fname].append(body)
            files[fname]=rule.profile
            name=item['entry']
            entries[name]=hx(pc)
            item['bytes']=b.size
            item['file']=fname
            provenance.append(item)
            seen.add(pc)
    docs={}
    for name,bodies in sorted(groups.items()):
        ext=[d for _,d in sorted(declarations[name].items())]
        docs[name]=prelude+'\n'.join(ext)+'\n\n'+'\n\n'.join(bodies)+'\n}\n'
    relpath='families/'+unit+'-plan.json'
    cfg=dict(functions=entries,imports=imports,profiles=files,symbolic_review=[],
             evidence='clean-match-r1/'+relpath+'. Provisional signatures and names. Review by body.')
    docs['unit.json']=json.dumps(cfg,indent=2,sort_keys=True)+'\n'
    plan=dict(role=role,input_revision=inv.revision,source_unit=unit,stock=PIN['prx'],
            entries=provenance,rejected=rejected,functions=len(entries),
            bytes=sum(item['bytes'] for item in provenance),
            source_keys={n:sha(s.encode()) for n,s in docs.items()})
    return docs,plan

def write_or_check(unit,docs,plan,write,root=ROOT):
    require(not write or root==ROOT,'archived sources are immutable')
    dest=root/'src'/unit
    if write:dest.mkdir(exist_ok=False)
    for name,body in docs.items():
        path=dest/name
        if write:
            with path.open('x',encoding='utf-8',newline='\n') as f:f.write(body)
        assert path.read_text(encoding='utf-8')==body,path
    assert set(p.name for p in dest.glob('*.cpp'))==set(docs)-{'unit.json'}
    target=ROOT_FAMILY/(unit+'-plan.json')
    if write:dump(target,plan)
    else:assert read(target)==plan
    print(unit,plan['functions'],'whole candidates',plan['bytes'],'bytes',len(plan['rejected']),'rejected')
    print(Counter(r['template'] for r in plan['entries']))
    print(Counter(plan['rejected'].values()).most_common(10))

def run(n,role,unit,write,rules,prelude=PRELUDE,snapshot=None):
    assert re.fullmatch('[a-z][a-z0-9_]*',unit)
    root=ROOT
    if snapshot is not None:
        require(not write and snapshot>n,'replay is read only')
        verified(snapshot)
        root=OUT/'source-snapshots'/f'build-{snapshot:04d}'
        pins=read(OUT/f'build-{snapshot:04d}/inputs.json')['sources']
        assert all(filehash(root/f)==key for f,key in pins.items())
        assert {f.relative_to(root).as_posix() for f in (root/'src').glob('*/unit.json')}=={
               f for f in pins if f.endswith('/unit.json')}
    inv=Inventory(n)
    occupied=set()
    for path in (root/'src').glob('*/unit.json'):
        if path.parent.name!=unit:
            occupied.update(int(x,16) for x in read(path)['functions'].values())
    docs,plan=build_candidates(inv,role,rules,unit,occupied,prelude=prelude,root=root)
    write_or_check(unit,docs,plan,write,root)
    return plan

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    snapshot={'seeds01':20,'clones01':22}.get(a.unit)
    run(a.revision,a.mode,a.unit,a.write,recipes(),snapshot=snapshot)
