"""Regression for wrappers whose incoming arguments survive without moves.
The offline machine runs stock lifted code. Clean byte checks are separate.
"""
from families import *
from genclone import check_callee,recipes
from dataclasses import replace
import sys
sys.path.insert(0,str(ROOT.parent/'reconstructed'))
from stock_vm import Machine,Program

def run():
    symbols={k:int(p,16) for k,p in read(OUT/'build-0054/symbols.json').items()}
    target=verified(54)
    old=verified(52)
    inv=Inventory(54,128)
    release=next(r for r in recipes() if r.stem=='returnToPool')
    candidates=inv.groups[inv.bodies[release.pc].key]
    accepted=[];rejected=[]
    for pc in candidates:
        try:check_callee(inv,release,inv.bodies[pc])
        except Reject:rejected.append(hx(pc))
        else:accepted.append(hx(pc))
    assert len(accepted)==10 and len(rejected)==22
    engine=Program()
    gp=0x08bb1d60
    class Writes(Machine):
        def store(self,p,x,n=4):
            if hasattr(self,'log') and p<self.base+len(self.mem)-1024:
                self.log.append((p,x&((1<<(8*n))-1),n))
            super().store(p,x,n)
    m=Writes(engine,0x08ba0000,0x80000)
    m.r[28]=gp
    proofs=[]
    def expect(pc,name):
        assert target[pc]['name']==name
        proofs.append(dict(pc=hx(pc),name=name,sha=target[pc]['stock_sha256']))
    tests=0
    for gpvar,stride,wrapper,encode,decode,typ in (
          (0x08badef8,3344,0x089902b4,0x08b67368,0x08b65c68,'Ped'),
          (0x08badefc,2080,0x089902f4,0x08b6cc28,0x08b65cc4,'Vehicle'),
          (0x08badf08,544,0x08990334,0x08b66a10,0x08b65d28,'Object')):
        expect(encode,'make'+typ+'Handle')
        expect(decode,'resolveHandle_'+hx(decode))
        expect(wrapper,'handleOf'+typ)
        expect(wrapper+32,'find'+typ+'ByHandle')
        for pc,callee in ((wrapper,encode),(wrapper+32,decode)):
            assert target[pc]['stock_sha256']==old[pc]['stock_sha256']
            assert old[pc]['name']=='returnToPool_'+hx(pc)
            assert hx(pc) in rejected
            assert target[pc]['targets']['12'][2]==callee
            assert target[pc]['targets']['16'][2]==gpvar
        base=0x08bf1000;pool=0x08bf0000;status=0x08bf0100
        m.store(gpvar,pool);m.store(pool,base);m.store(pool+4,status);m.store(pool+8,4)
        for i in range(4):
            for flag in (0,1,7,0x7f,0x80,0x81,0xfe,0xff):
                m.store(status+i,flag,1)
                ptr=base+i*stride;handle=i*256+flag
                m.log=[]
                assert m.run(wrapper,ptr)==handle
                assert m.run(wrapper+32,handle)==ptr
                assert m.run(wrapper+32,handle^1)==0
                assert m.run(wrapper+32,handle^128)==0
                assert not m.log
                tests+=4
        m.log=[]
        for i in (-1,4,7):
            assert m.run(wrapper,base+i*stride)==0xffffffff
            assert m.run(wrapper+32,i*256)==0
            tests+=2
        assert not m.log
    # Calling the old one-argument declaration would allow arbitrary a1.
    # Check null, insertion, a move, same-parent reinsertion and removal.
    expect(0x0895b9c8,'initialize_0895b9c8')
    expect(0x0897317c,'initializeBase_0897317c')
    expect(0x08972d80,'markFrame')
    a,b,obj=0x08bf8000,0x08bf9000,0x08bfa000
    for f in (a,b):
        m.store(f+8,f+8);m.store(f+12,f+8);m.store(f+152,f)
        m.store(f+3,0x40,1)
    events=[]
    m.store(obj+4,0)
    oldparent=0
    for parent in (0,a,a,b,0,b,a,0):
        m.log=[]
        result=m.run(0x0895b9c8,obj,parent)
        assert not m.external and result==obj and m.load(obj+4)==parent
        for f in (a,b):
            expected=(obj if f==parent else f)+8
            assert m.load(f+8)==m.load(f+12)==expected
        if parent:
            assert m.load(obj+8)==m.load(obj+12)==parent+8
            assert m.load(parent+3,1)==0x43
        assert len(m.log)==1+2*bool(oldparent)+6*bool(parent)
        events.append(dict(previous=hx(oldparent),current=hx(parent),writes=[list(x) for x in m.log]))
        oldparent=parent
    # Order matters even when there is no HI16/LO16 ambiguity.
    rows=read(OUT/'build-0054/functions.json');ref=Reference()
    negative=0
    for r in rows:
        rel=r['relocations']
        if not r['exact'] or len([a for a in rel if a[1]==4])<2:continue
        pos=[j for j,(_,k,_) in enumerate(rel) if k==4][:2]
        f=Elf((OUT/'build-0054'/r['object']).read_bytes()).functions()[r['name']]
        if f.relocs!=tuple(tuple(x) for x in rel):continue # table aliases reviewed separately
        changed=list(f.relocs)
        i,j=pos
        changed[i],changed[j]=changed[j],changed[i]
        try:bind(ref,int(r['pc'],16),replace(f,relocs=tuple(changed)),symbols)
        except Reject as err:assert str(err)=='PRX record order',err
        else:raise AssertionError(r['pc'])
        negative+=1
    assert negative>50
    return dict(build=54,handle_calls=tests,frame_transitions=events,exact_entries=proofs,
                verified_destinations=accepted,refused_destinations=rejected,
                swapped_call_sequences_rejected=negative,lifted_sha=sha(engine.source),
                oracle='Offline lifted US instructions. No PPSSPP, hardware or replacement claim.')

if __name__=='__main__':
    report=run()
    dump(ROOT_FAMILY/'abi-0054-r2.json',report)
    print(report['handle_calls'],len(report['frame_transitions']),report['swapped_call_sequences_rejected'])
