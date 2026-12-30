"""Reviewed semantic exemplars. Slots refer to zero-based instruction positions.
A fixed operand can never vary unless it has an explicit typed binding here.
"""
from dataclasses import dataclass

@dataclass(frozen=True)
class Recipe:
    pc:int
    stem:str
    group:str
    text:str
    bindings:dict
    profile:str='gp'
    derived:tuple=()

def call(i,name,signature):
    return i,'call',name,signature
def data(i,name,typ,mode='address'):
    return i,mode,name,'extern '+typ
def value(i,role='unsigned',factor=1):
    return i,role,'',factor

# Types describe visible fields and the observed caller ABI only. An opaque
# declaration is intentionally incomplete where the full class is unknown.
PRELUDE="""// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
"""

def recipes():
    c,d,v=call,data,value
    yield Recipe(0x08850180,'selectVariant','events',"""
U @name(void*,EventObject* item,Half event){
    U result;
    switch(event){
        case 119: @choose(&@manager,&result,&item->previous,@a,@na); break;
        case 137: @choose(&@manager,&result,&item->previous,@b,@nb); break;
        case 143: @choose(&@manager,&result,&item->previous,@c,@nc); break;
        case 159: @choose(&@manager,&result,&item->previous,@d,@nd); break;
        default: return @fallback(&@manager,item,event);
    }
    return result;
}""",dict(manager=d(2,'selection','Manager @'),choose=c(19,'chooseVariant','void @(Manager*,U*,U*,U,U)'),
        a=v(18),na=v(20),b=v(27),nb=v(29),c=v(35),nc=v(37),d=v(43),nd=v(45),
        fallback=c(50,'defaultVariant','U @(Manager*,EventObject*,Half)')))
    yield Recipe(0x0884e980,'acceptsType','types',"""
Byte @name(void*,U key){
    return @first()==key || Byte(@second()==key || Byte(@third()==key));
}""",dict(first=c(6,'typeKey','U @()'),second=c(10,'typeKey','U @()'),third=c(14,'typeKey','U @()')))
    yield Recipe(0x08804bec,'construct','constructors',"""
void* @name(void* self){
    @init(self);
    static_cast<const U**>(self)[@member]=@table;
    return self;
}""",dict(init=c(3,'initializeBase','void @(void*)'),table=d(5,'vtable','const U @[]'),
         member=v(7,'field32',4)))
    yield Recipe(0x08827194,'initialize','constructors',"""
void* @name(void* self){
    @init(self);
    return self;
}""",dict(init=c(3,'initializeBase','void @(void*)')))
    for pc,profile in ((0x08804ce0,'gp'),(0x0881c738,'stream')):
        yield Recipe(pc,'destroyDerived','destructors',"""
struct @type { Byte base[@member]; const U* methods; };
void @name(@type* self,U flags){
    if(self){
        self->methods=@table;
        @base(self,0);
        if(flags&1)@release(self);
    }
}""",dict(table=d(7,'vtable','const U @[]'),member=v(9,'field32'),
           base=c(11,'finishBase','void @(void*,U)'),release=c(16,'deleteObject','void @(void*)')),profile)
    yield Recipe(0x0881b048,'destroyMember','destructors',"""
struct @type { Byte base[@member]; const U* methods; };
void @name(@type* self,U flags){
    if(self){
        self->methods=@table;
        @dispose(self);
        @base(self,0);
        if(flags&1)@release(self);
    }
}""",dict(table=d(7,'vtable','const U @[]'),member=v(9,'field32'),dispose=c(10,'dispose','void @(void*)'),
        base=c(13,'finishBase','void @(void*,U)'),release=c(18,'deleteObject','void @(void*)')))
    yield Recipe(0x0884c6b4,'destroyObject','destructors',"""
void @name(void* self,U flags){
    if(self){
        @finish(self);
        if(flags&1)@release(self);
    }
}""",dict(finish=c(7,'dispose','void @(void*)'),release=c(12,'deleteObject','void @(void*)')))
    yield Recipe(0x088040b8,'destroyService','destructors',"""
struct @type { U data; const U* methods; };
void @name(@type* self,U flags){
    if(self){
        self->methods=@table;
        @slot=0;
        if(self)self->methods=@base;
        if(flags&1)@release(self);
    }
}""",dict(table=d(4,'vtable','const U @[]'),slot=d(8,'service','void* @','gp'),
        base=d(9,'vtable','const U @[]'),release=c(15,'deleteObject','void @(void*)')))
    yield Recipe(0x08b6572c,'createService','constructors',"""
void @name(){
    void* result=0;
    void* object=@reserve(@size);
    if(object){
        @init(object);
        result=object;
    }
    @slot=result;
    @attach(@registry(),@slot);
}""",dict(reserve=c(5,'allocateObject','void* @(U)'),size=v(6),init=c(10,'initializeBase','void @(void*)'),
         registry=c(13,'getRegistry','void* @()'),slot=d(14,'service','void* @','gp'),
         attach=c(16,'attachService','void @(void*,void*)')))
    yield Recipe(0x0881b0b4,'createInArena','constructors',"""
void* @name(){
    void* result=0;
    void* object=@reserve(&@heap,@size);
    if(object){
        @init(object);
        result=object;
    }
    return result;
}""",dict(heap=d(3,'arena','Arena @'),size=v(4),reserve=c(7,'allocateFrom','void* @(Arena*,U)'),
         init=c(12,'initializeBase','void @(void*)')))
    yield Recipe(0x08b65c24,'releasePoolEntry','pools',"""
void @name(Pool* pool,Byte* object){
    int i=int(object-pool->data)/@stride;
    pool->status[i]|=128;
    if(i<pool->first)pool->first=i;
}""",dict(stride=v(1)))
    yield Recipe(0x08807cb8,'returnToPool','pools',"""
void @name(Byte* object){
    @release(@pool,object);
}""",dict(release=c(3,'discardEntry','void @(Pool*,Byte*)'),pool=d(4,'pool','Pool* @','gp')))
    yield Recipe(0x088301fc,'callWithObject','delegates',"""
U @name(){ return @action(&@object); }""",
            dict(action=c(3,'dispatch','U @(void*)'),object=d(1,'object','Manager @')))
    yield Recipe(0x0881af58,'forward','delegates',"""
U @name(U a,U b,U c,U d){ return @action(a,b,c,d); }""",
            dict(action=c(2,'delegate','U @(U,U,U,U)')))
    yield Recipe(0x08807890,'dispatchAndClear','delegates',"""
U @name(U a,U b,U c,U d){
    @action(a,b,c,d);
    return 0;
}""",dict(action=c(2,'invoke','void @(U,U,U,U)')))
    yield Recipe(0x08a11758,'dispatchWithCursor','delegates',"""
U @name(Byte* thread,U arg){
    @action(thread,arg,thread+16);
    return 0;
}""",dict(action=c(2,'withCursor','void @(Byte*,U,Byte*)')))
