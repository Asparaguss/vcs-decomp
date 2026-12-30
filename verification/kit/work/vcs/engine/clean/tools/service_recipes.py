"""Second revision of the SEEDS01 constructor. Keep the first evidence immutable."""
from dataclasses import replace
from genclone import *
from recipes import call

def factory():
    r=next(r for r in recipes() if r.pc==0x08b6572c)
    return replace(r,bindings={**r.bindings,'reserve':call(5,'reserveObject','void* @(U)')})

def correction(write=False):
    first=ROOT_FAMILY/'seeds01-plan.json'
    unit='seeds01'
    inv=Inventory(18)
    rules=[factory() if r.pc==factory().pc else r for r in recipes()]
    docs,plan=build_candidates(inv,'seeds',rules,unit,set())
    old=read(first)
    assert plan['functions']==old['functions'] and plan['bytes']==old['bytes']
    original=OUT/'source-snapshots/build-0020/src/seeds01'
    new=ROOT/'src/seeds01'
    output=ROOT_FAMILY/'seeds01-r2-plan.json'
    report=read(OUT/'build-0020/inputs.json')['sources']
    for n,body in docs.items():
        assert filehash(original/n)==old['source_keys'][n]==report['src/seeds01/'+n]
        if n=='unit.json':
            cfg=read(original/n)
            cfg['imports']['reserveObject_08abe278']=cfg['imports'].pop('allocateObject_08abe278')
            assert json.loads(body)==cfg
            cfg['evidence']=cfg['evidence'].replace('seeds01-plan','seeds01-r2-plan')
            body=json.dumps(cfg,indent=2,sort_keys=True)+'\n'
            plan['source_keys'][n]=sha(body.encode())
        else:
            oldtext=(original/n).read_text().replace('allocateObject_08abe278','reserveObject_08abe278')
            if n=='constructors_gp.cpp':
                # Sorting the external declarations moves this one prototype.
                proto='void* reserveObject_08abe278(U);\n'
                assert oldtext.count(proto)==body.count(proto)==1
                assert oldtext.replace(proto,'')==body.replace(proto,'')
            else:assert oldtext==body
        if write and (new/n).read_text()!=body:
            assert filehash(new/n)==filehash(original/n) and not output.exists()
            (new/n).write_text(body,encoding='utf-8',newline='\n')
        assert filehash(new/n)==plan['source_keys'][n]
    plan['revision_of']=filehash(first)
    if write:dump(output,plan)
    else:assert read(output)==plan
    print('Original seed and updated service declaration reproduced')

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('correction','clones'))
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    if a.mode=='correction':
        assert a.revision==18
        correction(a.write)
    else:run(a.revision,'clones','clones04',a.write,[factory()],snapshot=48)
