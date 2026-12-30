"""Typed families for frame collection and strided member clearing."""
from genclone import *
from dataclasses import replace
from recipes import Recipe,value
INDEX=0x088336f4
CLEAR=0x08ab4198
HEAD="""#include "../frame_index/parts.hpp"
using clean_frame::collectFrameParts;
using clean_frame::ModelRoot;
typedef unsigned U;
extern "C" {
"""

def rules():
    yield Recipe(INDEX,'indexModelParts','fields',"""
struct @type {
    Byte prefix[0x50];
    ModelRoot* model;
    Byte rest[@member-0x54];
    RenderFrame* parts[@count];
};
void @name(@type* self){
    for(int i=0;i<@count;i++)self->parts[i]=0;
    collectFrameParts(self->model,self->parts);
}""",dict(member=value(4,'field32'),count=value(6,'signed')),derived=((9,'same','member'),))
    yield Recipe(CLEAR,'clearRowHeads','fields',"""
struct @type {
    U prefix[@member];
    U rows[16][@stride];
};
void @name(@type* self){
    for(int i=0;i<16;i++)self->rows[i][0]=0;
}""",dict(member=value(1,'field32',4),stride=value(5,'signed',4)))

def typed(b,a):
    require(not b.issues and b.shape==a.shape and a.pc in (INDEX,CLEAR),'wrong series')
    require(len(b.variables)==len(a.variables),'missing role')
    index=a.pc==INDEX
    varied={4,6,9} if index else {1,5}
    for ref,actual in zip(a.variables,b.variables):
        if ref.index not in varied:require(ref==actual,'fixed operand')
        else:
            require((actual.index,actual.role,actual.kind,actual.segment,actual.mate)==
                    (ref.index,ref.role,0,-1,-1),'nonconstant or mismatched field')
    if index:
        field=b.at(4)
        limit=b.at(6)
        address=b.at(9)
        require(field.role=='field32' and address.role=='signed' and field.value==address.value,
                'pointer does not address the field being cleared')
        require(0x54<field.value<32768 and field.value%4==0,'frame array alignment')
        require(0<limit.value<=32767,'frame count')
        require((b.at(10).value,b.at(10).kind,b.at(11).value)==(0x0885f668,4,0x50),'collection target or owner')
        # ADDIU and SW express one field after checking the base, shape and value.
        return replace(b,variables=tuple(replace(x,role='field32') if x.index==9 else x for x in b.variables))
    require(b.at(3).value==16 and b.at(1).role=='field32','wrong clear loop')
    require(all(b.at(i).value>0 and b.at(i).value%4==0 for i in (1,5)),'unaligned clear layout')
    return b

def run_frame(n,mode,unit,write):
    require(re.fullmatch(mode+r'[0-9]+',unit),'unit')
    inv=Inventory(n,64)
    require(inv.checked[0x0885f668]['name']=='collectFrameParts','unverified owner')
    for path in ('src/frame/frame.hpp','src/frame_index/parts.hpp'):
        pins=read(OUT/f'build-{n:04d}/inputs.json')['sources']
        require(filehash(ROOT/path)==pins[path],'frame layouts changed since anchor')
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
    docs,plan=build_candidates(inv,mode,rules(),unit,occupied,prelude=HEAD)
    cfg=json.loads(docs['unit.json'])
    cfg['imports']['collectFrameParts']='0885f668'
    if unit=='seeds09':
        cfg['evidence']='clean-match-r1/families/seeds09-typed-plan.json. Earlier void-pointer proposal retained in experiments/stage115-1.'
    docs['unit.json']=json.dumps(cfg,indent=2,sort_keys=True)+'\n'
    plan['rejected'].update(problems)
    plan['source_keys']['unit.json']=sha(docs['unit.json'].encode())
    require(plan['functions']>0,'empty batch')
    if unit=='seeds09':
        # The earlier void-pointer layout remains reproducible as a rejected proposal.
        dest=ROOT/'src'/unit
        dest.mkdir(exist_ok=True)
        path=ROOT_FAMILY/'seeds09-typed-plan.json'
        if write:
            for name,text in docs.items():
                candidate=dest/name
                if candidate.exists() and candidate.read_text(encoding='utf-8')!=text:
                    require(filehash(candidate)==filehash(OUT/'experiments/stage115-1'/name),
                            'unrecognized previous seed')
                candidate.write_text(text,encoding='utf-8',newline='\n')
            dump(path,plan)
        require(read(path)==plan and all(filehash(dest/k)==v for k,v in plan['source_keys'].items()),
                'typed seed plan mismatch')
        print(unit,plan['functions'],'whole candidates',plan['bytes'],'bytes')
    else:write_or_check(unit,docs,plan,write)
    return plan

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    run_frame(a.revision,a.mode,a.unit,a.write)
