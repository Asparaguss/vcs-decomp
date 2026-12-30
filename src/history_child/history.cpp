#include "../memory/allocator.hpp"
#include "../history_init/history.hpp"

namespace clean_channels {
extern "C" History* initHistoryBase(History*);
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

extern "C" const OwnerMethods vtable_08ba5418;

static inline Byte storeState(Owner* self){return self->state=0;}

extern "C" Owner* prepareHistoryOwner(Owner* self)
{
    clean_channels::initHistoryBase(reinterpret_cast<clean_channels::History*>(self));
    self->methods=&vtable_08ba5418;
    self->child=0;
    self->value=storeState(self);
    return self;
}
}
