"""Replay the retail render queues and materialize logical expectations independently."""
from packed_checks import Guest,Program,bits,fp
from families import *
from stock_vm import fl
from itertools import product
import sys
import math
CALLS='drawDefaultLevel fadeDistantPart drawNearPart queueNearPart drawFarPart queueFarPart drawModelLevel queueBlade queueTail drawDistantPart drawMidPart drawClosePart queueMidPart queueClosePart drawNearWhole fadeNearWhole drawFarWhole fadeFarWhole fadeRoot'.split()
LISTS=[(0x08c72220,20,16),(0x08c72268,6,20),(0x08be4420,200,16),(0x08c722c0,30,16)]
POOL=0x08d00000
KEY=0x08d09000
ITEM=0x08d10000
GEOMETRY=ITEM+0x8000
FRAME=ITEM+0xa000
ROOTFRAME=ITEM+0xb000
PARENT=ITEM+0xc000
EYE=ITEM+0xd000

class Draw(Guest):
    def __init__(self,program,symbols,ref):
        super().__init__(program,0x08ba0000,0x200000)
        self.r[28]=BASE+ref.gp
        self.s=symbols
        self.allocations=[]
        self.draws=[]
        self.sync=[]
        def allocate(vm):
            idx=len(vm.allocations)
            q,count,stride=LISTS[idx]
            n=count*stride
            assert vm.r[4]==n
            p=POOL+0x1000*idx
            vm.allocations.append([p,n])
            vm.put(p-8,b'\xa6'*(n+16))
            vm.r[2]=p
        self.hooks[symbols['reserveArray']]=allocate
        self.store(symbols['drawIndex'],0)
        self.run(symbols['startDrawQueues'])
        assert self.load(symbols['drawIndex'])==19
        actual=[self.load(symbols['drawTable']+4*i) for i in range(19)]
        assert actual==[symbols[n] for n in CALLS] and len(set(actual))==19
        assert len(self.allocations)==4
        for (q,n,stride),(p,size) in zip(LISTS,self.allocations):
            assert self.load(q+stride*4)==p and self.load(q+4)==0 and self.load(q+stride+4)==bits(100000000.)
            assert self.check(q)==([],list(range(p,p+size,stride)))
    def check(self,q):
        idx=[v[0] for v in LISTS].index(q)
        _,n,stride=LISTS[idx]
        pool,size=self.allocations[idx]
        assert self.get(pool-8,8)==self.get(pool+size,8)==b'\xa6'*8
        seen=set()
        def walk(first):
            last=first+stride
            node=first
            out=[]
            while node!=last:
                prev=node
                node=self.load(prev+stride-4)
                assert self.load(node+stride-8)==prev
                if node!=last:
                    assert pool<=node<pool+size and (node-pool)%stride==0 and node not in seen
                    out.append(node)
                    seen.add(node)
            return out
        active=walk(q)
        free=walk(q+2*stride)
        assert len(seen)==n
        return active,free
    def insert(self,q,item,depth,alpha):
        self.store(KEY,item)
        self.store(KEY+4,bits(depth))
        self.store(KEY+8,alpha|0x8c4d2e00)
        return self.run(self.s['insertSaved' if q==LISTS[1][0] else 'insertDraw'],q,KEY)
    def clear(self,q):
        if q==LISTS[0][0]:self.run(self.s['clearMainDrawQueue'])
        elif q==LISTS[1][0]:self.run(self.s['clearMainSavedQueue'])
        else:self.run(self.s['clearDrawQueue'],q)
        assert not self.check(q)[0]

def limits(m,q,max_count,stride):
    cases=0
    count=0
    recycle='recycleSaved' if stride==20 else 'recycleDraw'
    idx=[x[0] for x in LISTS].index(q)
    pool,size=m.allocations[idx]
    for mode in ('ascending','descending','repeated','edge'):
        baseline=m.check(q)
        free=baseline[1]
        assert not baseline[0]
        expected=[]
        for i in range(max_count):
            depth=fp(dict(ascending=i-1,descending=max_count-i,repeated=i%3,edge=[0.,-0.,-1.,1.,1e8,1.e9][i%6])[mode])
            item=ITEM+i*64
            alpha=(i*17+2)&255
            p=m.insert(q,item,depth,alpha)
            assert p==free.pop(0)
            k=next((k for k,t in enumerate(expected) if t[2]>=depth),len(expected))
            expected.insert(k,(p,item,depth,alpha))
            active,available=m.check(q)
            assert active==[t[0] for t in expected] and free==available
            assert m.load(p)==item and m.load(p+4)==bits(depth)
            if stride==20:assert m.load(p+8,1)==alpha
            count+=1
        snapshot=(m.get(q,4*stride+4),m.get(pool,size))
        assert not m.insert(q,0xdead,0.5,22)
        assert snapshot==(m.get(q,4*stride+4),m.get(pool,size))
        for j in ('first','last','middle'):
            k={'first':0,'last':len(expected)-1,'middle':len(expected)//2}[j]
            node=expected.pop(k)[0]
            m.run(m.s[recycle],q,node)
            assert m.check(q)==([t[0] for t in expected],[node])
            inserted=m.insert(q,ITEM+0x5000,2.,254)
            assert node==inserted
            k=next((k for k,t in enumerate(expected) if t[2]>=2),len(expected))
            expected.insert(k,(node,ITEM+0x5000,2.,254))
            assert m.check(q)==([t[0] for t in expected],[])
        m.clear(q)
        assert m.check(q)[1]==[t[0] for t in reversed(expected)]
        cases+=1
    # The guest uses c.lt.s and stops on false, including unordered operands.
    depths=[3.,1.,math.nan,4.,-1.]
    special=[]
    for j,d in enumerate(depths):
        p=m.insert(q,ITEM+64*j,d,j)
        k=next((k for k,t in enumerate(special) if not t[1]<d),len(special))
        special.insert(k,(p,d))
        assert m.check(q)[0]==[t[0] for t in special]
    order=[(m.load(addr)-ITEM)//64 for addr,d in special]
    m.clear(q)
    return dict(queue=hx(q),capacity=max_count,stride=stride,full_rejections=cases,reuse=cases*3,
                ordered_inserts=count,unordered_probe_order=order)

def pending(m):
    # Both geometry and matrix sync use the lifted instructions. Only the
    # final opaque draw is intercepted in this queue-order test.
    s=m.s
    def draw(vm):
        vm.draws.append(vm.r[4])
        vm.r[2]=vm.r[4]
    m.hooks[s['drawDefaultLevel']]=draw
    m.store(ITEM+4,FRAME)
    m.store(ITEM+24,PARENT)
    m.store(PARENT+4,ROOTFRAME)
    for f in [FRAME,ROOTFRAME]:
        m.store(f+0x98,f)
        for k in range(4):m.store(f+0x50+20*k,bits(1.))
    m.store(s['eyePoint'],EYE)
    for name,value in [('closePartSq',25),('testPartSq',16),('nearPartSq',100),('farPartSq',225)]:
        m.store(s[name],bits(value))
    normal=LISTS[0][0]
    def order(name,depth,flags,facing,pitch,full=False):
        m.store(ITEM+42,flags,2)
        m.store(FRAME+0x84,bits(facing))
        m.store(s['vehicleRangeSq'],bits(depth))
        m.store(s['clumpPitch'],bits(pitch))
        m.draws.clear()
        if full:
            for i in range(20):assert m.insert(normal,ITEM+0x100+i*64,i,0)
        assert m.run(s[name],ITEM)==ITEM
        active,free=m.check(normal)
        new=[p for p in active if m.load(p)==ITEM]
        assert len(new)<=1
        z=m.load(new[0]+4) if new else None
        m.clear(normal)
        return list(m.draws),z
    tests=0
    by_kind=Counter()
    eps=lambda v:[fl(bits(v)+i) for i in (-1,0,1)]
    for verb,size in product(('draw','queue'),('Near','Far','Mid','Close')):
        name=verb+size+'Part'
        for depth,flags,facing,pitch in product([t for x in (16,25,100,225) for t in eps(x)],
                (0x10,0x810,0x110,0x50,0x850),(-2.,-0.,.5,2.,5.),eps(.2)):
            active=dict(Near=depth<100,Far=depth<225,Mid=25<=depth<225,Close=depth<25)[size]
            tests+=1
            gated=depth>16 and not flags&0x800 and pitch<fp(.2)
            direct=size=='Mid' or name=='drawClosePart'
            cull=gated and facing>0 and (direct or flags&0x100 or fp(facing*facing)>fp(depth*fp(0.1)))
            want=[];key=None
            if active and not cull:
                if verb=='draw':want=[ITEM]
                else:
                    if size=='Near' and flags&64:key=bits(fp(depth-fp(0.0001)))
                    elif size=='Far' and flags&64:key=bits(depth)
                    else:key=bits(fp(depth+facing))
            actual=order(name,depth,flags,facing,pitch)
            assert actual==(want,key),(name,depth,hex(flags),facing,pitch,actual,(want,key))
            by_kind['outside' if not active else 'culled' if cull else 'opaque' if want else 'queued']+=1
    for size,depth in (('Near',18),('Far',97),('Mid',36),('Close',13)):
        # When the ordinary queue is full the eligible part draws immediately.
        assert order('queue'+size+'Part',depth,0x810,1.,0.,True)==([ITEM],None)
    order_inputs=[(2.0,ITEM),(1.0,ITEM+0x100),(2.0,ITEM+0x200),(3.0,ITEM+0x300),(1.0,ITEM+0x400)]
    for depth,p in order_inputs:
        m.f[12]=bits(depth)
        assert m.run(s['enqueueLevel'],p,0)==1
    m.draws.clear()
    m.run(s['drawPendingLevels'])
    assert m.draws==[p for _,p in sorted(order_inputs,key=lambda e:-e[0])]
    before=list(m.draws)
    m.clear(normal)
    return dict(boundary_calls=tests,by_path=dict(by_kind),full_draws=4,reverse_walk=before)

def entities(m):
    s=m.s
    normal,second=LISTS[2][0],LISTS[3][0]
    def enqueue(i,flags):
        p=ITEM+i*128
        m.store(p+0x4c,flags)
        m.store(p+0x50,0)
        m.f[12]=bits(float(i))
        return m.run(s['enqueueEntity'],p)
    assert enqueue(0,0)
    assert m.load(m.check(normal)[0][0])==ITEM and not m.check(second)[0]
    for i in range(1,31):assert enqueue(i,0x2000)==1
    assert len(m.check(second)[0])==30 and len(m.check(normal)[0])==1
    assert enqueue(31,0x2000)==1
    assert [m.load(node) for node in m.check(normal)[0]]==[ITEM,ITEM+31*128]
    for i in range(32,230):assert enqueue(i,0)==1
    for flags in (0x2000,0):
        prior=[m.check(q) for q in (second,normal)]
        assert enqueue(230,flags)==0
        assert prior==[m.check(q) for q in (second,normal)]
    assert len(m.check(normal)[0])==200
    events=[]
    def state(vm):
        key,val=vm.r[4:6]
        assert key==6 and val in (0,1)
        events.append(['state',val])
    def render(vm):
        assert vm.r[5]==1
        events.append(['draw',vm.r[4]])
    m.hooks[s['setRadarState']]=state
    m.hooks[s['drawQueuedObject']]=render
    m.store(s['models'],GEOMETRY)
    m.store(s['modelCount'],3)
    for i,(kind,flags) in enumerate([(1,1024),(1,0),(2,1024)]):
        model=GEOMETRY+0x100+0x100*i
        m.store(GEOMETRY+4*i,model)
        m.store(model+0x10,kind,1)
        m.store(model+0x3a,flags,2)
        p=ITEM+128*(i+31)
        m.store(p+0x50,1);m.store(p+0x56,i,2)
    m.run(s['drawMainEntities'])
    assert events==[['draw',ITEM+128*33],['draw',ITEM+128*32],['state',0],['draw',ITEM+128*31],['state',1]]
    assert len(m.check(normal)[0])==200
    m.clear(normal);m.clear(second)
    return dict(preferred=30,fallback=1,normal=200,full_rejections=2,commands=events)

def replay(n):
    s={k:int(p,16) for k,p in read(OUT/f'build-{n:04d}/symbols.json').items()}
    targets=verified(n)
    engine=Program()
    m=Draw(engine,s,Reference())
    saturation=[limits(m,*row) for row in LISTS]
    thresholds=pending(m)
    fallback=entities(m)
    functions=set();covered=set()
    for pc,entry in registry().items():
        for span in entry['ranges'].split():
            a,b=(int(x,16) for x in span.split('-'))
            ins={v for v in m.visited if a<=v<b}
            if ins:functions.add(pc);covered.update(ins)
    assert covered==m.visited
    assert functions-targets.keys() <= {0x08973704}
    entry_ids={hx(p):targets[p]['stock_sha256'] for p in sorted(functions) if p in targets}
    exposed=['reserveArray','drawDefaultLevel','setRadarState','drawQueuedObject']
    assert m.external==set(s[name] for name in exposed)
    return dict(revision=n,matched=entry_ids,stock_only=sorted(hx(p) for p in functions-targets.keys()),
                hooks=exposed,lifted_sha256=sha(engine.source),registered={name:hx(s[name]) for name in CALLS},
                buffers=m.allocations,limits=saturation,thresholds=thresholds,entities=fallback,
                scope='Offline lifted US instructions. Synthetic frames, axes, depths and queue buffers. No graphics submission, pixel or emulator claim.')
if __name__=='__main__':
    n=int(sys.argv[1])
    data=replay(n)
    path=ROOT_FAMILY/f'draw-queue-checks-{n:04d}.json'
    if '--write' in sys.argv and not path.exists():dump(path,data)
    assert read(path)==data
    print(len(data['matched']),'whole matches',data['stock_only'],'stock only',len(data['hooks']),'external hooks')
    print(data['thresholds'],data['entities'])
