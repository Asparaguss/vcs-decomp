"""Lift the US camera initialization and actual GE ambient-alpha wrappers offline."""
from draw_queue_checks import Guest,Program,bits,fp,fl,product,ITEM,PARENT,FRAME,ROOTFRAME,KEY
from families import *
import sys

BUF=0x08d25000
GUARD=bytes([0xa6])*72

def camera(m,s):
    p=s['sceneCamera']
    m.store(KEY+4,FRAME)
    modes=[-1,0,1,2,36,37,38,32767]
    count=0
    special=0
    for active,mode,ds,ls in product(range(3),modes,[0.,.75,1.,1.2,2.4],[.3,.99,1.,1.25]):
        for i in range(3):m.store(p+0x70+0x260*i,(mode if i==active else 37 if mode not in (1,37) else 0)&0xffff,2)
        m.store(p+0x50,active,1)
        m.store(p+0x7a0,bits(ds))
        m.store(p+0x7a8,bits(ls))
        before=m.get(p,0x7ac)
        m.run(s['setDrawCamera'],KEY)
        assert before==m.get(p,0x7ac)
        assert m.load(s['drawCamera'])==KEY and m.load(s['eyePoint'])==FRAME+64
        def square(d,k):
            f=fp(fp(d)*k)
            return bits(f*f)
        for key,k in [('near',50),('mid',70),('wide',90),('close',50),('far',110)]:
            assert m.load(s[key+'PartSq'])==square(ds,k)
        assert m.load(s['alphaRangeSq'])==m.load(s['alphaFadeSq'])==square(ls,70)
        use_limit=mode in (1,37)
        assert m.load(s['testPartSq'])==(bits(1e6) if use_limit else square(ls,20))
        count+=1
        special+=use_limit
    return dict(cases=count,special=special,slots=3)

def wrapper(m,s):
    g=s['geDisplay']
    m.store(ITEM+24,PARENT)
    m.store(PARENT+4,ROOTFRAME)
    m.store(ROOTFRAME+0x98,ROOTFRAME)
    m.store(s['sceneCamera']+0x7a0,bits(1.))
    m.store(s['sceneCamera']+0x7a8,bits(1.))
    m.run(s['setDrawCamera'],KEY)
    counts=Counter()
    def render(vm):
        assert vm.r[4]==ITEM
        assert vm.load(g)==BUF+4 and vm.load(BUF)==(0x5d000000|alpha)
        assert vm.get(BUF+4,60)==GUARD[:60]
        vm.put(BUF+4,standin)
        vm.store(g,BUF+4+len(standin))
        vm.r[2]=ITEM
        counts['draws']+=1
    m.hooks[s['drawDefaultLevel']]=render
    for alpha,num in product([*range(256),0x1234,0x81000000],(0,1,7)):
        standin=bytes([0x27,0x47,0x60,0xac])*num
        m.store(PARENT+20,alpha)
        for fn,limit in [('drawAlphaLevel',0),('fadeDistantPart',50),('fadeFarWhole',110),('fadeRoot',70)]:
            for delta in ((-1,0,1) if limit else (0,)):
                m.put(BUF-8,GUARD)
                m.store(g,BUF)
                tail=m.get(g+4,20)
                prior=counts['draws']
                if fn=='drawAlphaLevel':
                    expected=True
                    m.run(s[fn],ITEM,alpha)
                else:
                    if fn=='fadeRoot':
                        m.store(ROOTFRAME+0x80,bits(float(limit))+delta)
                        expected=delta<0
                    else:
                        m.store(s['vehicleRangeSq'],bits(float(limit*limit))+delta)
                        expected=delta>=0
                    assert m.run(s[fn],ITEM)==ITEM
                counts[fn]+=1
                assert counts['draws']==prior+int(expected)
                commands=(struct.pack('<I',0x5d000000|alpha)+standin+struct.pack('<I',0x5d0000ff)) if expected else b''
                assert m.load(g)==BUF+len(commands) and m.get(g+4,20)==tail
                assert m.get(BUF-8,len(GUARD))==GUARD[:8]+commands+GUARD[8+len(commands):]
    return counts

def replay(n):
    s={k:int(p,16) for k,p in read(OUT/f'build-{n:04d}/symbols.json').items()}
    targets=verified(n)
    engine=Program()
    m=Guest(engine,0x08ba0000,0x200000)
    m.r[28]=BASE+Reference().gp
    c=camera(m,s)
    a=wrapper(m,s)
    functions=set();covered=set()
    for pc,entry in registry().items():
        for span in entry['ranges'].split():
            start,end=(int(x,16) for x in span.split('-'))
            ins={v for v in m.visited if start<=v<end}
            if ins:functions.add(pc);covered.update(ins)
    assert covered==m.visited
    assert functions-targets.keys() <= {0x08973704,0x089462f0}
    assert m.external=={s['drawDefaultLevel']}
    assert all(s[k] in functions and s[k] in targets for k in ('readSecond','readWord_0894530c','drawAlphaLevel','setDrawCamera','fadeRoot','fadeDistantPart','fadeFarWhole'))
    return dict(revision=n,matched={hx(p):targets[p]['stock_sha256'] for p in sorted(functions) if p in targets},
                stock_only=sorted(hx(p) for p in functions-targets.keys()),lifted_sha256=sha(engine.source),
                camera=c,alpha=a,scope='Offline US instructions with synthetic camera data. Opaque draw replaced by a service that advances by 0, 1 or 7 words. Command bytes only. No GE or emulator execution.')
if __name__=='__main__':
    n=int(sys.argv[1])
    data=replay(n)
    path=ROOT_FAMILY/f'alpha-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['matched']),'whole matches',data['stock_only'],'stock only',data['camera'],data['alpha'])
