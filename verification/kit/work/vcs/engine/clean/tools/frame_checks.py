"""Follow the incoming mask through the original frame visitor and both flag operations."""
from packed_checks import Guest,Program,bits,fp
from families import *
from genclone import recipes,check_callee
from itertools import product
import sys

VISIT=0x08972e68
ENABLE=0x08aa23f8
DISABLE=0x08aa2420
ADD=0x089452d0
REMOVE=0x089452e0
FRAME=0x08bd1000
ITEMS=[0x08bd2000+0x100*i for i in range(5)]
NODES=[x+8 for x in ITEMS]
STOP=0x08bd6000

def frame_moves(m,s):
    children=[FRAME+0x100*i for i in range(1,7)]
    a,b,c,d,e,f=children
    for p in (FRAME,*children):
        m.put(p,bytes(176));m.store(p+0x98,p)
        m.store(p+8,p+8);m.store(p+12,p+8)
    def attach(parent,child):
        assert m.run(s['attachFrame'],parent,child)==parent
        assert m.load(child+4)==parent and m.load(parent+0x90)==child
        assert m.load(child+0x98)==m.load(parent+0x98)
        assert m.load(child+3,1)&2 and m.load(m.load(parent+0x98)+3,1)&1
    def chain(parent):
        p=m.load(parent+0x90)
        found=[]
        while p:
            assert p not in found and m.load(p+4)==parent
            found.append(p)
            p=m.load(p+0x94)
        return found
    for parent,child in ((a,c),(c,d),(FRAME,b),(FRAME,a),(FRAME,e),(b,f)):attach(parent,child)
    # Linking the subtree updates the immediate child. setFrameRoot explicitly walks descendants.
    assert m.load(c+0x98)==a and m.load(d+0x98)==a
    m.run(s['setFrameRoot'],FRAME,FRAME)
    assert all(m.load(p+0x98)==FRAME for p in children)
    assert chain(FRAME)==[e,a,b] and chain(a)==[c] and chain(c)==[d]
    calls=[]
    def visit(vm):
        child,value=vm.r[4:6]
        assert value==0xdecade
        calls.append(child)
        vm.r[2]=child if len(calls)<2 else 0
    m.hooks[STOP]=visit
    assert m.run(s['visitChildren'],FRAME,STOP,0xdecade)==FRAME and calls==[e,a]
    m.hooks.pop(STOP)
    attach(b,a)
    assert chain(FRAME)==[e,b] and chain(b)==[a,f] and chain(a)==[c]
    assert m.run(s['unlinkFrame'],a)==a and chain(b)==[f]
    assert m.load(a+4)==m.load(a+0x94)==0 and m.load(a+0x98)==a
    assert m.load(c+0x98)==FRAME
    m.run(s['setFrameRoot'],a,a)
    assert all(m.load(p+0x98)==a for p in (a,c,d))
    return dict(early_stop=calls,tree=chain(FRAME),detached=chain(a),remaining=chain(b))

def flags(m,s):
    cases=0
    masks=[0,1,2,0x40,0x100,0x800,0x8000,0xffff,0x10000,0x80000800,0xffffffff]
    for count in range(6):
        frame=FRAME
        header=frame+8
        m.store(header,NODES[0] if count else header)
        m.store(header+4,NODES[count-1] if count else header)
        for i,p in enumerate(ITEMS):
            m.put(p,b'\xb6'*52)
            m.store(p+4,frame)
            m.store(p+8,NODES[i+1] if i+1<count else header)
            m.store(p+12,NODES[i-1] if i>0 else header)
        for op,mask,initial in product((ENABLE,DISABLE),masks,(0,0xffff,0x5555,0xaaaa)):
            expected=[]
            for j,p in enumerate(ITEMS):
                prior=(initial^(j*0x203))&65535
                m.store(p+42,prior,2)
                after=prior if j>=count else (prior|mask if op==ENABLE else prior&~mask)&65535
                expected.append(m.get(p,42)+after.to_bytes(2,'little')+m.get(p+44,8))
            assert m.run(VISIT,frame,op,mask)==frame
            assert [m.get(p,52) for p in ITEMS]==expected
            cases+=1
    # Change the links while traversing. The visitor saves next before the callback.
    seen=[]
    def modifying(vm):
        p,x=vm.r[4:6]
        assert x==0x800
        seen.append(p)
        vm.store(p+8,FRAME+8)
        vm.r[2]=p if len(seen)<3 else 0
    m.hooks[STOP]=modifying
    assert m.run(VISIT,FRAME,STOP,0x800)==FRAME and seen==ITEMS[:3]
    m.hooks.pop(STOP)
    return dict(cases=cases,mutation=seen)

def replay(n):
    inv=Inventory(n,208)
    s={k:int(p,16) for k,p in read(OUT/f'build-{n:04d}/symbols.json').items()}
    targets=inv.checked
    old=verified(98)
    classifier=next(r for r in recipes() if r.stem=='initialize')
    for p,label in [(ENABLE,'enableLevelFlags'),(DISABLE,'disableLevelFlags')]:
        assert targets[p]['name']==label and old[p]['name']=='initialize_'+hx(p)
        assert targets[p]['stock_sha256']==old[p]['stock_sha256']
        try:check_callee(inv,classifier,inv.bodies[p])
        except Reject as err:assert 'second argument' in str(err)
        else:raise AssertionError(hx(p))
    engine=Program()
    m=Guest(engine,0x08ba0000,0xa0000)
    m.r[28]=BASE+inv.ref.gp
    movement=frame_moves(m,s)
    masks=flags(m,s)
    assert m.external=={STOP}
    entries=[ENABLE,DISABLE,ADD,REMOVE,VISIT]+[s[k] for k in ('visitChildren','attachFrame','unlinkFrame','setFrameRoot','markFrame')]
    assert set(entries)<=m.visited
    return dict(revision=n,matched={hx(p):targets[p]['stock_sha256'] for p in entries},
                movement=movement,masks=masks,lifted_sha256=sha(engine.source),
                scope='Offline lifted US instructions. Synthetic lists. A test callback changes the list and returns early. No other hook.')
if __name__=='__main__':
    n=int(sys.argv[1])
    data=replay(n)
    path=ROOT_FAMILY/f'frame-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['matched']),'whole matches',data['masks']['cases'],'flag visits',data['movement'])
