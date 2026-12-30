"""Synthetic display calls, short selectors and repeated GP substitutions."""
from display_recipes import *
from packed_checks import Guest,Program
import sys
from itertools import product

def display(n):
    inv=Inventory(n,184)
    path=OUT/f'build-{n:04d}'
    symbols={k:int(p,16) for k,p in read(path/'symbols.json').items()}
    targets=inv.checked
    old=verified(98)
    plans=[read(ROOT_FAMILY/(name+'08-plan.json')) for name in ('seeds','clones')]
    generated={int(e['pc'],16):e for plan in plans for e in plan['entries']}
    ref=inv.ref
    engine=Program()
    m=Guest(engine,0x08ba0000,0x60000)
    m.r[28]=BASE+ref.gp
    key1,key7=symbols['codeKey1'],symbols['codeKey7']
    for name,p in [('CHEAT1',key1),('CHEAT7',key7)]:
        offset=p-BASE-ref.byname['.sdata'].addr
        assert ztext(ref.data('.sdata'),offset)==name
    display,labels,message=0x08bd4000,0x08bd6000,0x08bd8000
    events=[]
    def create():m.store(symbols['service_08bb3438'],display)
    def hook(name,count,fn):
        def f(vm):
            args=vm.r[4:4+count]
            events.append([name,*args])
            vm.r[2]=fn(*args) or 0
        m.hooks[symbols[name]]=f
    hook('createService_08b657e8',0,create)
    hook('reserveObject',1,lambda size:labels)
    hook('initLabelService',1,lambda q:q)
    hook('resolveLabel',2,lambda q,idx:message)
    hook('displayLabel',5,lambda *args:0)
    hook('opcodeShort_08afb4e8',1,lambda x:0)
    controls=0
    trials=0
    observed={}
    for rule in rules():
        anchor=inv.bodies[rule.pc]
        assert old[rule.pc]['stock_sha256']==targets[rule.pc]['stock_sha256']
        for pc in inv.groups[anchor.key]:
            b=inv.bodies[pc]
            assert targets[pc]['name']==generated[pc]['entry']
            entry,source,ext=generate(rule,typed(anchor,anchor),typed(b,anchor))
            # The 0131 label-service integration resolved the actual return type.
            # Pin the original generated body, then check the complete typed file.
            typed_message='const unsigned short* message=resolveLabel'
            old_message='U message=resolveLabel'
            assert source.count(typed_message)==1
            previous=source.replace(typed_message,old_message)
            assert sha(previous.encode())==generated[pc]['source_sha256']
            if n>=132:
                unit='src/'+targets[pc]['unit']
                def pinned(build):
                    folder=OUT/f'build-{build:04d}'
                    audit=read(OUT/'audit'/('v2-'+folder.name+'.json'))
                    assert filehash(folder/'inputs.json')==audit['pins']['inputs']
                    snapshot=OUT/'source-snapshots'/folder.name/unit
                    assert filehash(snapshot)==read(folder/'inputs.json')['sources'][unit]
                    return snapshot.read_text(encoding='utf-8')
                before,after=pinned(130),pinned(n)
                assert before.count(previous)==after.count(source)==1
                assert before.replace(old_message,typed_message).replace(
                    'displayLabel(U*,U,int','displayLabel(U*,const unsigned short*,int')==after
                assert entry['source_sha256']==sha(source.encode())
            flip=rule.pc==FLIP
            arg=b.at(33 if flip else 34).value
            observed[hx(pc)]=dict(sha=targets[pc]['stock_sha256'],argument=arg)
            # Every unchanged non-parameter and every relocation is fixed.
            def reject(other):
                nonlocal controls
                try:generate(rule,typed(anchor,anchor),typed(other,anchor))
                except Reject:controls+=1
                else:raise AssertionError((rule.stem,hx(pc),'accepted mutation'))
            for v in b.variables:
                invalid=0 if v.index==34 and not flip else v.value+1
                reject(replace(b,variables=tuple(replace(x,value=invalid) if x.index==v.index else x for x in b.variables)))
                if v.kind:reject(replace(b,variables=tuple(replace(x,kind=2) if x.index==v.index else x for x in b.variables)))
            if flip:
                reject(replace(b,variables=tuple(replace(x,value=symbols['codeApplied']) if x.index in (33,36) else x for x in b.variables)))
            reject(replace(b,shape=b.shape[1:]))
            for ui,known,value,count in product((False,True),(False,True),(0,1,255),(0,0xfffffffe)):
                m.store(symbols['service_08bb3438'],display if ui else 0)
                m.store(symbols['labelService'],labels if known else 0)
                m.store(symbols['codeApplied'],0,1)
                m.store(symbols['codeCount'],count)
                if flip:m.put(arg-1,bytes([0x55,value,0xaa]))
                events.clear()
                m.run(pc)
                expected=[]
                if not ui:expected.append(['createService_08b657e8'])
                if not known:expected.extend([['reserveObject',0x994],['initLabelService',labels]])
                expected+=[['resolveLabel',labels,key1 if flip else key7],['displayLabel',display,message,1,0,1]]
                if flip:assert m.get(arg-1,3)==bytes([0x55,int(not value),0xaa])
                else:expected.append(['opcodeShort_08afb4e8',arg])
                assert events==expected
                assert m.load(symbols['codeApplied'],1)==1 and m.load(symbols['codeCount'])==(count+1000)&0xffffffff
                trials+=1
    assert len(observed)==len(generated)==12 and trials==288 and controls>300
    assert set(m.hooks)==m.external
    return dict(revision=n,entries=observed,negatives=controls,calls=trials,lifted_sha256=sha(engine.source),
                hooks=sorted(hx(k) for k in m.hooks),scope='Lifted US instructions with synthetic services. No execution in a running game.')
if __name__=='__main__':
    n=int(sys.argv[1])
    data=display(n)
    path=ROOT_FAMILY/f'display-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['entries']),'exact',data['calls'],'guest calls',data['negatives'],'rejections')
