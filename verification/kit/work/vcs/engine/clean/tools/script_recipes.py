"""Readable source templates for argument collection and dispatch.
All cursor offsets and array element indices are invariant within each shape.
"""
from genclone import run
from recipes import Recipe,call as c,data as d,value as v
import argparse

PRELUDE="""// US VCS script handlers. Layout and service names are provisional.
// Collector advances the cursor before subsequent reads of the argument array.
typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
"""

def op(pc,name,hi,call,count,body,profile='gp',derived=(),**kwargs):
    slots=dict(params=d(hi,'scriptParameters','int @[32]'),
               fetch=c(call,'collectParameters','void @(ScriptThread*,U*,int,int*)'))
    slots.update(kwargs)
    text='int @name(ScriptThread* t){\n    @fetch(t,&t->cursor,'+str(count)+',@params);\n'
    if body:text+='    '+body+'\n'
    text+='    return 0;\n}'
    return Recipe(pc,name,'script',text,slots,profile,derived)

def pool(i):return d(i,'objectPool','ObjectPool* @','gp')
def entity(i):return c(i,'resolveHandle','U* @(ObjectPool*,int)')
def manager(i):return c(i,'getDirector','void* @()')
def counter(i):return d(i,'scriptCounter','int @','gp')

def handlers():
    yield op(0x08883b5c,'dispatchOne',2,6,1,'@act(@params[0]);',
             act=c(8,'opcodeAction','void @(int)'))
    yield op(0x08886d48,'dispatchTwo',2,8,2,'@act(@params[0],@params[1]);',
             act=c(11,'opcodePair','void @(int,int)'))
    yield op(0x08885eac,'keepMaximum',2,6,1,
             '@best=@best > @params[0] ? @best : @params[0];',best=counter(9))
    yield op(0x08886904,'keepMinimum',2,6,1,
             '@best=@best < @params[0] ? @best : @params[0];',best=counter(9))
    # Same-pool and different-pool variants need separate exemplars. Aliasing
    # a repeated target or merging two distinct targets is never inferred.
    for pc,name in ((0x08808400,'assignPeerTask'),(0x088085f0,'assignTargetTask')):
        yield op(pc,name,2,8,2,
             """U* actor=@actor(@actors,@params[0]);
    U* target=@lookup(@targets,@params[1]);
    actor[115]&=~256u;
    @task(actor,@action,target);""",
             actor=entity(11),actors=pool(10),lookup=entity(15),targets=pool(13),
             task=c(23,'assignTask','void @(U*,int,U*)'),action=v(22))
    yield op(0x08af27f0,'directTarget',2,8,2,
             """U* target=@lookup(@targets,@params[1]);
    @order(@director(),@params[0],@action,target);""",
             lookup=entity(11),targets=pool(10),director=manager(13),action=v(17),
             order=c(18,'orderTarget','void @(void*,int,int,U*)'))
    yield op(0x08807f54,'assignActorTask',2,6,1,
             """U* actor=@lookup(@actors,@params[0]);
    actor[115]&=~256u;
    @task(actor,@action);""",
             lookup=entity(9),actors=pool(8),task=c(16,'assignAction','void @(U*,int)'),action=v(17))
    yield op(0x08af2524,'directAction',2,6,1,
             '@order(@director(),@params[0],@action);',
             director=manager(8),order=c(12,'orderAction','void @(void*,int,int)'),action=v(13))
    yield op(0x089d82b0,'dispatchShort',2,6,1,'@act(short(@params[0]));',
             act=c(10,'opcodeShort','void @(short)'))
    yield op(0x088861c4,'consumeArguments',1,5,'@arity','',arity=v(3))
    yield op(0x0888600c,'addCounter',2,6,1,'@total+=@params[0];',
             total=d(9,'scriptTotal','U @','gp'))
    yield op(0x0888417c,'setValue',2,6,1,'@value=@params[0];',
             value=d(10,'scriptValue','U @','gp'))
    yield op(0x0898fbe4,'setToggle',2,6,1,
             """if(@params[0]){ @flag=1; goto done; }
    @flag=0;
done:""",flag=d(13,'scriptToggle','Byte @','gp'))
    yield op(0x08b2bed8,'setObjectWord',5,8,2,
             """U* target=@lookup(@targets,@params[0]);
    target[@member]=@params[1];""",'stream',lookup=entity(11),targets=pool(10),
             member=v(14,'field32',4))
    for pc,name,typ,scale in ((0x08a1288c,'toggleWordFlag','U',4),
                              (0x08ae6a38,'toggleByteFlag','signed char',1)):
        cast='@lookup(@targets,@params[0])'
        if scale==1:cast='reinterpret_cast<signed char*>('+cast+')'
        yield op(pc,name,5,8,2,typ+'* target='+cast+""";
    if(@params[1]){
        target[@member]|=@bit;
    }else{
        int clearMask=~@bit;
        target[@member]&=clearMask;
    }""",'stream',derived=((19,'same','member'),(20,'complement','bit'),(22,'same','member')),
             lookup=entity(11),targets=pool(10),member=v(16,'field'+str(scale*8),scale),bit=v(17))

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    run(a.revision,a.mode,a.unit,a.write,handlers(),prelude=PRELUDE)
