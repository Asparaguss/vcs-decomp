"""Additional small VCS families. ABI assumptions are kept separate from M2."""
from recipes import Recipe,call as c,data as d,value as v,PRELUDE
from genclone import run
from families import *
EXTRA=PRELUDE.replace('extern "C" {','''struct Axes {float x,y,z;};
struct Owner { U matrix[16];void* owned;U state,flags; };
extern "C" {''')
def rules():
    yield Recipe(0x08938f04,'serviceParameter','services',"""
U @name(U param){
    if(!@slot)@create();
    return @action(@slot,param);
}""",dict(slot=d(1,'service','void* @','gp'),create=c(6,'createService','void @()'),action=c(9,'passToService','U @(void*,U)')))
    yield Recipe(0x08805310,'serviceValue','services',"""
U @name(){
    if(!@slot)@create();
    return @action(@slot);
}""",dict(slot=d(1,'service','void* @','gp'),create=c(5,'createService','void @()'),action=c(7,'queryService','U @(void*)')))
    yield Recipe(0x0887eb38,'serviceAction','services',"""
U @name(){
    if(!@slot)@create();
    @action(@slot);
    return 0;
}""",dict(slot=d(1,'service','void* @','gp'),create=c(5,'createService','void @()'),action=c(7,'runService','void @(void*)')))
    yield Recipe(0x08833730,'applyPair','members',"""
U @name(void* self,U arg){
    @first(self,arg);
    return @second(self);
}""",dict(first=c(3,'applyFirst','void @(void*,U)'),second=c(5,'applySecond','U @(void*)')))
    yield Recipe(0x0881b210,'forwardPair','members',"""
U @name(void*,U a,U b){ return @action(a,b); }
""",dict(action=c(3,'passPair','U @(U,U)')))
    yield Recipe(0x0897f8f8,'deleteIfOwned','cleanup',"""
void @name(void* self,U flags){
    if(self && (flags&1))@free(self);
}""",dict(free=c(6,'deleteObject','void @(void*)')))
    yield Recipe(0x088303fc,'greaterValue','float',"""
float @name(const float* a,const float* b){ return *a<=*b ? *b : *a; }""",{})
    yield Recipe(0x088307b4,'applyXYZ','float',"""
U @name(void* self,const Axes* p){ return @action(self,p->x,p->y,p->z); }
""",dict(action=c(4,'withXYZ','U @(void*,float,float,float)')))
    yield Recipe(0x08b66a58,'poolOffset','pools',"""
int @name(const Pool* p,const Byte* item){ return int(item-p->data)/@stride; }
""",dict(stride=v(1)))
    yield Recipe(0x08b67310,'resetEntries','pools',"""
void @name(Pool* p){
    for(int i=0;i<p->count;++i){
        p->status[i]|=128;
        p->status[i]&=~127;
    }
}""",{})
    yield Recipe(0x08b6a294,'liveEntries','pools',"""
int @name(const Pool* p){
    int n=0;
    for(int i=0;i<p->count;++i)if(!Byte((p->status[i]&128)!=0))++n;
    return n;
}""",{})
    yield Recipe(0x089b9a94,'initializeAndRegister','services',"""
void @name(){
    @init(&@storage);
    @registerSlot(&@cleanup);
}""",dict(storage=d(1,'storage','Manager @'),init=c(3,'setupInstance','void @(void*)'),
        registerSlot=c(5,'registerHandler','void @(U*)'),cleanup=d(6,'cleanup','U @','gp')))
    yield Recipe(0x08b6a358,'destroyDescriptor','cleanup',"""
struct @type { Byte prefix[36]; const U* methods; };
void @name(@type* self,U flags){
    if(self){
        self->methods=@first;
        if(self){
            self->methods=@second;
            if(self)self->methods=@base;
        }
        if(flags&1)@free(self);
    }
}""",dict(first=d(3,'vtable','const U @[]'),second=d(7,'vtable','const U @[]'),
           base=d(11,'vtable','const U @[]'),free=c(17,'deleteObject','void @(void*)')),'gp_nosourcedebug1')
    yield Recipe(0x088876bc,'destroyPair','cleanup',"""
void @name(const U** self,U flags){
    if(self){
        self[@index]=@first;
        if(self)self[@index]=@second;
        if(flags&1)@free(self);
    }
}""",dict(first=d(4,'vtable','const U @[]'),second=d(8,'vtable','const U @[]'),
           index=v(7,'field32',4),free=c(14,'deleteObject','void @(void*)')),derived=((10,'same','index'),))
    yield Recipe(0x0883072c,'releaseOwnedMatrix','cleanup',"""
void @name(Owner* self,U flags){
    if(self){
        if((self->flags&1) && self->owned)@release(self->owned);
        if(flags&1)@free(self);
    }
}""",dict(release=c(14,'releaseOwned','void @(void*)'),free=c(19,'deleteObject','void @(void*)')),'gp_nosourcedebug1')
    yield Recipe(0x0896f3e4,'visitRecords','records',"""
void @name(){
    @each(@table,@count,@size,@methods);
}""",dict(table=d(1,'records','Byte @[]'),methods=d(2,'methodInfo','const U @[]'),count=v(3),
           size=v(4),each=c(7,'applyToRecords','void @(void*,U,U,const U*)')))

if __name__=='__main__':
    args=argparse.ArgumentParser()
    args.add_argument('revision',type=int)
    args.add_argument('mode',choices=('seeds','clones'))
    args.add_argument('unit')
    args.add_argument('--write',action='store_true')
    a=args.parse_args()
    snapshot={'seeds07':79,'clones07':81}.get(a.unit)
    run(a.revision,a.mode,a.unit,a.write,rules(),prelude=EXTRA,snapshot=snapshot)
