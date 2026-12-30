"""Verify the latest small whole functions and exercise their observable ABI.
Every external operation has a named, logged hook. Signatures remain provisional.
"""
from genclone import generate
from utility_recipes import *
from dataclasses import replace
import sys
sys.path.insert(0,str(ROOT.parent/'reconstructed'))
from stock_vm import Machine,Program,bits,fl
from itertools import product

class Trial(Machine):
    def __init__(self,source):
        super().__init__(source,0x08ba0000,0x80000)
        self.r[28]=0x08bb1d60
        self.registers={}
    def setup(self):
        self.calls=[]
        self.changes=[]
        self.external.clear()
        self.hooks.clear()
    def store(self,p,x,n=4):
        if hasattr(self,'changes') and p<self.base+len(self.mem)-2048:
            self.changes.append((p,x&((1<<(8*n))-1),n))
        super().store(p,x,n)
    def target(self,p,count,init=None,floats=0):
        assert p not in self.hooks
        def call(_):
            self.calls.append([p,*self.r[4:4+count],*self.f[12:12+floats]])
            if init is not None:self.store(init,OBJECT)
            self.r[2]=SENTINEL
        self.hooks[p]=call

OBJECT=0x08bf0400
STATUS=0x08bf00e0
SENTINEL=0x31527fea
ARG=0x88888889

def exercise(machine,rule,b):
    m=machine
    stem=rule.stem
    field=lambda name:b.at(rule.bindings[name][0]).value
    count=0
    def run(*args):
        nonlocal count
        count+=1
        m.setup()
        return m.run(b.pc,*args)
    if stem in ('serviceAction','serviceValue','serviceParameter'):
        slot=field('slot')
        n=1+(stem=='serviceParameter')
        for initial in (0,OBJECT):
            m.store(slot,initial)
            m.setup()
            m.target(field('create'),0,slot)
            m.target(field('action'),n)
            count+=1
            result=m.run(b.pc,ARG)
            assert result==(0 if stem=='serviceAction' else SENTINEL)
            assert m.calls==([[field('create')]] if not initial else [])+[[field('action'),OBJECT]+([ARG] if n==2 else [])]
            assert m.load(slot)==OBJECT
    elif stem in ('applyPair','forwardPair','applyXYZ','initializeAndRegister','visitRecords'):
        m.setup()
        if stem=='applyPair':calls=[[field('first'),OBJECT,ARG],[field('second'),OBJECT]]
        if stem=='forwardPair':calls=[[field('action'),ARG,39]]
        if stem=='applyXYZ':
            vec=[bits(2.5),bits(-0.),bits(-17.)]
            for i,x in enumerate(vec):m.store(STATUS+4*i,x)
            calls=[[field('action'),OBJECT,*vec]]
        if stem=='initializeAndRegister':calls=[[field('init'),field('storage')],[field('registerSlot'),field('cleanup')]]
        if stem=='visitRecords':calls=[[field('each'),field('table'),field('count'),field('size'),field('methods')]]
        for x in calls:
            m.target(x[0],1 if stem=='applyXYZ' else len(x)-1,floats=3 if stem=='applyXYZ' else 0)
        m.changes=[]
        count+=1
        result=m.run(b.pc,OBJECT,STATUS if stem=='applyXYZ' else ARG,39)
        assert not m.changes and m.calls==calls,(hex(b.pc),m.calls,calls)
        assert result==SENTINEL
    elif stem=='poolOffset':
        m.store(OBJECT,STATUS)
        for i in (-2,0,1,7):
            assert run(OBJECT,STATUS+field('stride')*i)==i&0xffffffff and not m.changes
    elif stem=='greaterValue':
        for a,z in product((bits(4.),bits(0.),bits(-0.),bits(-2.),0x7fc00000),repeat=2):
            m.store(OBJECT,a);m.store(STATUS,z)
            run(OBJECT,STATUS)
            assert not m.changes and m.f[0]==(z if fl(a)<=fl(z) else a)
    elif stem in ('resetEntries','liveEntries'):
        m.store(OBJECT+4,STATUS)
        for length in (0,1,3,7):
            m.store(OBJECT+8,length)
            flags=[0x01,0x82,0x7f,0x80,0xff,0x20,0xaa][:length]
            for i,q in enumerate(flags):m.store(STATUS+i,q,1)
            got=run(OBJECT)
            if stem=='resetEntries':
                assert m.changes==[(STATUS+i,x,1) for i,q in enumerate(flags) for x in (q|128,128)]
            else:assert not m.changes and got==sum(q<128 for q in flags)
    elif stem in ('destroyDescriptor','destroyPair','releaseOwnedMatrix','deleteIfOwned'):
        for data,flags,own,attached in product((0,OBJECT),(0,1,2,3),(0,1),(0,STATUS)):
            m.store(OBJECT+64,attached)
            m.store(OBJECT+72,own)
            m.setup()
            m.target(field('free'),1)
            if stem=='releaseOwnedMatrix':m.target(field('release'),1)
            count+=1
            m.run(b.pc,data,flags)
            expected=[]
            writes=[]
            if data:
                if stem=='releaseOwnedMatrix' and own and attached:expected.append([field('release'),attached])
                if flags&1:expected.append([field('free'),data])
                if stem in ('destroyDescriptor','destroyPair'):
                    offset=36 if stem=='destroyDescriptor' else field('index')
                    order=['first','second']+(['base'] if stem=='destroyDescriptor' else [])
                    writes=[(data+offset,field(k),4) for k in order]
            assert m.calls==expected and m.changes==writes,(hx(b.pc),m.calls,m.changes)
    else:raise AssertionError(stem)
    return count

def verify(n):
    v=Inventory(n,128)
    engine=Program()
    machine=Trial(engine)
    recipes={rule.pc:rule for rule in rules()}
    entries=[]
    refusals=Counter()
    for unit in ('seeds07','clones07'):
        plan=read(ROOT_FAMILY/(unit+'-plan.json'))
        for e in plan['entries']:
            seed=int(e['exemplar'],16)
            rule=recipes[seed]
            pc=int(e['pc'],16)
            a=v.bodies[seed];b=v.bodies[pc]
            row=v.checked[pc]
            assert row['name']==e['entry'] and row['unit']==unit+'/'+e['file'] and not row['symbolic']
            record,source,external=generate(rule,a,b)
            assert all(e[k]==w for k,w in record.items())
            pin=OUT/'source-snapshots'/f'build-{n:04d}'/'src'/row['unit']
            assert pin.read_text().count(source)==1
            cases=exercise(machine,rule,b)
            def reject(label,changed):
                try: generate(rule,a,changed)
                except Reject: refusals[label]+=1
                else: raise AssertionError((label,hx(pc)))
            reject('missing delay',replace(b,shape=b.shape[:-1]))
            reject('unknown target',replace(b,issues=('unknown',)))
            for i,op in enumerate(b.variables):
                def change(**attrs):
                    return replace(b,variables=b.variables[:i]+(replace(op,**attrs),)+b.variables[i+1:])
                reject('operand role',change(role='invalid'))
                if op.kind:
                    reject('relocation type',change(kind=op.kind^1))
                    reject('relocation segment',change(segment=op.segment^1))
                if op.mate>=0:reject('relocation pair',change(mate=op.mate+1))
                if op.role=='gp' and sum(x.role=='gp' and x.value==op.value for x in b.variables)>1:
                    reject('one GP use changed',change(value=op.value+4))
            entries.append(dict(pc=e['pc'],template=e['template'],cases=cases,bytes=b.size))
    return dict(revision=n,rows=entries,total=sum(r['cases'] for r in entries),negative=dict(refusals),
                bytes=sum(r['bytes'] for r in entries),lifted_sha256=sha(engine.source),
                scope='Offline lifted US bodies with explicit call stubs. Inferred signatures and names remain provisional.')

if __name__=='__main__':
    n=int(sys.argv[1])
    doc=verify(n)
    out=ROOT_FAMILY/f'utility-checks-{n:04d}.json'
    if '--write' in sys.argv and not out.exists():dump(out,doc)
    assert read(out)==doc
    print(len(doc['rows']),'functions',doc['total'],'invocations',sum(doc['negative'].values()),'rejections')
