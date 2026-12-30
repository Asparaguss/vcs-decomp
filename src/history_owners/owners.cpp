#include "../memory/allocator.hpp"
#include "../session_clock/session.hpp"
namespace clean_heap {
extern "C" {
extern Heap positionHeap;
void* allocateImage(Heap*,U);
}
}
namespace clean_history_owners {
using clean_heap::U;
using clean_heap::Byte;
typedef unsigned short Half;
struct Owner;
struct Child;
struct Actor;
struct OwnerMethod { short delta,pad; void (*call)(void*); };
struct ChildMethod { short delta,pad; void (*call)(void*,int); };
struct OwnerMethods { Byte prefix[152]; OwnerMethod activate; };
struct ChildMethods { Byte prefix[48]; ChildMethod apply; };
struct Owner {
    Byte prefix[10];
    short stamp;
    Byte rest[92];
    Actor* actor;
    const OwnerMethods* methods;
    Child* child;
    Byte state;
    Byte gap[3];
    U value;
    Half count;
    Byte opaque[90];
    Half code;
    Byte flagA,flagB;
    float x,y;
};
struct Child {
    Byte prefix[72];
    U flagsA,flagsB;
    Byte head[6];
    short model;
    Byte skip[4];
    const ChildMethods* methods;
    U handle;
    Byte gap[108];
    float a0,b0;
    Byte pad[4];
    float fraction;
    Byte body[144];
    U a,b,c;
    float total;
    U first,last,used;
    float samples[5];
    short stamp,time;
    float value;
    Byte tail[24];
};
using clean_heap::allocateImage;
using clean_heap::positionHeap;
using clean_session::Session;
struct Actor { Byte prefix[86]; short model; Byte rest[1828]; Half code; };
struct Snapshot { U words[88]; };
typedef char validLayout[sizeof(Owner)==0xe4 && sizeof(Child)==0x1c0 && sizeof(OwnerMethods)==0xa0 && sizeof(ChildMethods)==0x38 && sizeof(Actor)==0x77e && sizeof(Snapshot)==0x160 ? 1 : -1];
extern "C" {
Owner* prepareHistoryOwner(Owner*);
Child* initHistoryChild(Child*,Owner*);
extern const OwnerMethods ownerMethods;
extern U ownerCount;
void* reserveObject_08abe278(U);
extern Session storage_08bc8fc0;
void writeHalf_089d3450(Half*,U);
void connectHistoryOwner(Session*,Owner*,Actor*);
Snapshot* initActorSnapshot(Snapshot*,Actor*);
void pushOwnerSnapshot(Owner*,short,Snapshot*);
}
}
using namespace clean_history_owners;
static inline void base(Owner* self)
{
    prepareHistoryOwner(self);
    self->methods=&ownerMethods;
    self->count=0;
    self->flagA=0;
    self->flagB=0;
    self->x=0.f;
    self->y=0.f;
    ++ownerCount;
}
static inline void create(Owner* self)
{
    Child* result=0;
    Child* p=static_cast<Child*>(reserveObject_08abe278(sizeof(Child)));
    if(p){
        initHistoryChild(p,self);
        result=p;
    }
    self->child=result;
    self->child->a0=70.f;
    self->child->b0=100.f;
    self->child->fraction=0.4f/self->child->a0;
}
static inline Snapshot* snapshot(Actor* actor)
{
    Snapshot* result=0;
    Snapshot* p=static_cast<Snapshot*>(allocateImage(&positionHeap,sizeof(Snapshot)));
    if(p){
        initActorSnapshot(p,actor);
        result=p;
    }
    return result;
}
struct ApplyModel {
    Child* child; const ChildMethod* method; int model;
    void invoke()
    {
        method->call(reinterpret_cast<Byte*>(child)+method->delta,model);
    }
};
struct Activate {
    Owner* owner; const OwnerMethod* method;
    void invoke()
    {
        method->call(reinterpret_cast<Byte*>(owner)+method->delta);
    }
};
extern "C" Owner* initActorHistoryOwner(Owner* self,Actor* actor)
{
    base(self);
    connectHistoryOwner(&storage_08bc8fc0,self,actor);
    self->actor=actor;
    create(self);
    Child* child=self->child;
    ApplyModel apply={child,&child->methods->apply,actor->model};
    apply.invoke();
    Activate active={self,&self->methods->activate};
    active.invoke();
    writeHalf_089d3450(reinterpret_cast<Half*>(self),actor->code);
    pushOwnerSnapshot(self,self->stamp,snapshot(actor));
    return self;
}
