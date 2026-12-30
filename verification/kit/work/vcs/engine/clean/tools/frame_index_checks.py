"""Typed frame families. Only use authored memory in the US lift or isolated CPU harness."""
from offline_checks import *
from frame_recipes import INDEX,CLEAR,typed,replace,check_callee
from dataclasses import dataclass
from types import SimpleNamespace
import random

INDEXING={'indexModelParts_088336f4':(0x4f0,29),'indexModelParts_088a2e18':(0x3bc,11),
          'indexModelParts_08a59744':(0x600,10)}
CLEARING={'clearRowHeads_08ab4198':(48,48),'clearRowHeads_0895d3a0':(256,4)}
CALLEES=('collectFrameParts','indexChild','visitChildren','readWord_089452fc')
AREA=0x08bf0400
@dataclass(frozen=True)
class Case:
    name:str
    address:int
    args:tuple
    before:bytes
    after:bytes
    writes:tuple
    group:str
    result:int|None=None

def controls():
    inv=Inventory(116,64)
    rejected=Counter()
    def reject(k,op,*args):
        try:op(*args)
        except Reject:rejected[k]+=1
        else:raise AssertionError(k)
    for pc,seed in ((0x088a2e18,INDEX),(0x08a59744,INDEX),(0x0895d3a0,CLEAR)):
        a,b=inv.bodies[seed],inv.bodies[pc]
        typed(b,a)
        def mutant(key,**kw):
            return replace(b,variables=tuple(replace(x,**kw) if x.index==key else x for x in b.variables))
        for j,w in enumerate(b.shape):
            shape=list(b.shape)
            shape[j]=(w[0]^0x10000,*w[1:])
            reject('changed instruction or register',typed,replace(b,shape=tuple(shape)),a)
        for x in b.variables:
            for field,value in [('segment',1),('mate',11),('kind',6),('role','other')]:
                reject('operand '+field,typed,mutant(x.index,**{field:value}),a)
            reject('missing',typed,replace(b,variables=tuple(t for t in b.variables if t!=x)),a)
        for pos,value in ([(6,-1),(6,0),(6,0x8000),(4,b.at(4).value+4),(9,b.at(9).value+4),
                          (10,b.at(10).value+4),(11,84)] if seed==INDEX else
                         [(1,7),(1,0),(5,0),(5,3),(3,15)]):
            reject('target, count or layout',typed,mutant(pos,value=value),a)
        if seed==INDEX:
            for value in (0x50,0x55,0x8000):
                bad=replace(b,variables=tuple(replace(x,value=value) if x.index in (4,9) else x for x in b.variables))
                reject('mutually consistent invalid fields',typed,bad,a)
    reject('unknown arity',check_callee,inv,SimpleNamespace(stem='applyPair'),None)
    for role,pc in [('forward',0x08aff4b4),('dispatchAndClear',0x08ad3bf0),('callWithObject',0x08945070)]:
        reject('incompatible signature',check_callee,inv,SimpleNamespace(stem=role,bindings={'action':(1,)}),
               SimpleNamespace(at=lambda j:SimpleNamespace(value=pc)))
    return dict(rejected)

def fixtures():
    rng=random.Random(4340333)
    for name,(offset,stride) in CLEARING.items():
        for i in range(16):
            p=AREA+32+4*i
            before=rng.randbytes(1024)
            after=bytearray(before)
            writes=[]
            for j in range(16):
                site=p+offset+stride*j
                struct.pack_into('<I',after,site-AREA,0)
                writes.append((site,0,4))
            yield Case(name,AREA,(p,),before,bytes(after),tuple(writes),'strided')
    for name,(offset,count) in INDEXING.items():
        for i in range(32):
            # Each node except the root is linked from exactly one earlier node.
            shape=('empty','siblings','nested','duplicate','mixed','last','ignored','boundary')[i%8]
            n=0 if shape=='empty' else (8 if shape=='nested' else 5+i%6)
            data=bytearray(rng.randbytes(0x800+0xb0*(n+1)+32))
            def put(addr,value):struct.pack_into('<I',data,addr-AREA,value&0xffffffff)
            def node(k):return AREA+0x800+0xb0*k
            p=AREA+32+4*(i%4);model=AREA+0x740
            put(p+0x50,model);put(model+4,node(0))
            children=[[] for _ in range(n+1)]
            ids=[count-1]  # never index the root
            for k in range(1,n+1):
                parent=0 if shape in ('last','siblings','ignored') else k-1 if shape=='nested' else rng.randrange(k)
                children[parent].append(k)
                val=rng.randrange(1,count)
                if shape=='duplicate':val=3
                if shape=='ignored':val=(0,-1,-2147483648)[k%3]
                if shape=='last':val=count-1
                if shape=='boundary' and k==1:val=count
                ids.append(val)
            for k,kids in enumerate(children):
                put(node(k)+0x90,node(kids[0]) if kids else 0)
                put(node(k)+0xac,ids[k])
                if k==0:put(node(k)+0x94,0)
                for j,child in enumerate(kids):
                    put(node(child)+0x94,node(kids[j+1]) if j+1<len(kids) else 0)
            before=bytes(data)
            writes=[]
            def record(index,value):
                q=p+offset+4*index;put(q,value);writes.append((q,value,4))
            for j in range(count):record(j,0)
            def traverse(k):
                for child in children[k]:
                    if ids[child]>0:record(ids[child],node(child))
                    traverse(child)
            traverse(0)
            # The invalid id==count is confined to the padded test allocation.
            assert (data[p-AREA+offset+4*count:p-AREA+offset+4*count+4]!=before[p-AREA+offset+4*count:p-AREA+offset+4*count+4])==(shape=='boundary')
            yield Case(name,AREA,(p,),before,bytes(data),tuple(writes),shape)

def replay(n):
    m,engine,s,targets=start(n)
    observed=[];store=m.store;sp=m.r[29]
    def checked(p,x,n=4):
        if not (sp-8192<=p<sp+128):observed.append((p,x&((1<<(8*n))-1),n))
        store(p,x,n)
    m.store=checked
    tests=Counter();calls=Counter();details=[]
    for f in fixtures():
        observed.clear()
        m.put(f.address,f.before)
        m.run(s[f.name],*f.args)
        assert m.r[29]==sp and m.get(f.address,len(f.before))==f.after,(f.name,f.group)
        assert tuple(observed)==f.writes,(f.name,observed,f.writes)
        tests[f.group]+=1;calls[f.name]+=1
        details.append((f.name,f.args,sha(f.before),sha(f.after),f.writes))
    cov=coverage(m,s,targets,(*INDEXING,*CLEARING,*CALLEES))
    assert len(cov['matched'])==9
    return dict(**cov,tests=dict(tests),calls=dict(calls),cases=digest(details),
                rejected=controls(),body_hash=filehash(Path(__file__)),
                scope='Offline lifted US. Guarded id equal to capacity reproduces a write past the declared array. No hardware evidence or match credit.')
if __name__=='__main__':run('frame-index',replay)
