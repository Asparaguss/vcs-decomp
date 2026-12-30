"""Checked substitutions for two display clients. Ordinary C++ for every body."""
from genclone import *
from dataclasses import replace
from recipes import Recipe,data,value

PRELUDE="""#include "../clients/services.hpp"
using namespace clean_clients;
extern "C" {
void displayLabel(U*,const unsigned short*,int,int,int);
void opcodeShort_08afb4e8(short);
extern const char codeKey1[8],codeKey7[8];
extern Byte codeApplied;
extern U codeCount;
"""
FIXED=dict(displayLabel='089bb028',opcodeShort_08afb4e8='08afb4e8',
           codeKey1='08bade78',codeKey7='08badeb0',codeApplied='08bade5e',codeCount='08bb41a8',
           service_08bb3438='08bb3438',labelService='08baf748',createService_08b657e8='08b657e8',
           reserveObject='08abe278',initLabelService='089f620c',resolveLabel='089f6390')
FLIP=0x089895c4
SELECT=0x0898a4a8

def rules():
    for pc,name,label,action,bindings in [
        (FLIP,'toggleCode','codeKey1','@feature=!@feature;',dict(feature=data(33,'feature','Byte @','gp'))),
        (SELECT,'selectCode','codeKey7','opcodeShort_08afb4e8(@choice);',dict(choice=value(34,'selector')))]:
        yield Recipe(pc,name,'display',"""void @name(){
    U* out=display();
    const unsigned short* message=resolveLabel(labels(),"""+label+""");
    Byte enabled=1;
    displayLabel(out,message,1,0,1);
    """+action+"""
    codeApplied=enabled;
    codeCount+=1000;
}""",bindings,'gp_nosourcedebug1')

def typed(b,seed):
    require(not b.issues and b.shape==seed.shape,'different control flow')
    selector=seed.pc==SELECT
    require(selector or seed.pc==FLIP,'wrong anchor')
    indices={34} if selector else {33,36}
    require(len(b.variables)==len(seed.variables),'operand count')
    for s,t in zip(seed.variables,b.variables):
        if s.index not in indices:require(s==t,'fixed display operands')
    if not selector:
        x,y=b.at(33),b.at(36)
        require(x.role==y.role=='gp' and x.value==y.value and not x.kind and not y.kind,
                'toggle must load and store one byte')
        require(hx(x.value) not in FIXED.values(),'aliases fixed output')
        return b
    call=b.at(33)
    require((call.role,call.kind,call.value)==('call',4,0x08afb4e8),'wrong selector service')
    arg=b.at(34)
    # This one signed-short service argument has its own identity, even when
    # its numeric value happens to be the flag used on the earlier display call.
    require(arg.role=='unsigned' and not arg.kind and 1<=arg.value<=4,'unclassified short selector')
    return replace(b,variables=tuple(replace(x,role='selector') if x.index==34 else x for x in b.variables))

def run_display(n,mode,unit,write=False):
    require(re.fullmatch(mode+r'[0-9]+',unit),'unit')
    inv=Inventory(n,184)
    if mode=='clones':
        services='src/clients/services.hpp'
        original=OUT/'source-snapshots'/f'build-{n:04d}'/services
        pins=read(OUT/f'build-{n:04d}/inputs.json')['sources']
        require(filehash(original)==pins[services]==filehash(ROOT/services),
                'display and label helpers differ from the verified seed')
    occupied={int(p,16) for f in (ROOT/'src').glob('*/unit.json') if f.parent.name!=unit
              for p in read(f)['functions'].values()}
    problems={}
    for rule in rules():
        a=inv.bodies[rule.pc]
        for pc in inv.groups[a.key]:
            try:inv.bodies[pc]=typed(inv.bodies[pc],a)
            except Reject as err:
                require(pc!=a.pc,'seed no longer fits')
                problems[hx(pc)]=str(err)
                occupied.add(pc)
    docs,plan=build_candidates(inv,mode,rules(),unit,occupied,prelude=PRELUDE)
    cfg=json.loads(docs['unit.json'])
    cfg['imports'].update(FIXED)
    docs['unit.json']=json.dumps(cfg,indent=2,sort_keys=True)+'\n'
    plan['rejected'].update(problems)
    plan['source_keys']['unit.json']=sha(docs['unit.json'].encode())
    require(plan['functions']>0,'empty batch')
    write_or_check(unit,docs,plan,write)
    return plan

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    run_display(a.revision,a.mode,a.unit,a.write)
