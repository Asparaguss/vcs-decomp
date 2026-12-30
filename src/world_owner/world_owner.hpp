#ifndef CLEAN_WORLD_OWNER_HPP
#define CLEAN_WORLD_OWNER_HPP
#include "../slots/slots.hpp"
#include "../memory/allocator.hpp"
namespace clean_world_owner {
typedef unsigned U;
typedef unsigned char Byte;
struct Kind {};
using clean_slots::Owner;
template<class T> struct Array { T* first;T* end;T* limit; };
struct Callback {U shift,code;};
struct Listener {
    U count;
    virtual void notify(int);
};
struct ListenerRecord: Listener { Callback call;Owner* target; };
struct Handle {
    Listener* p;
    Handle(Listener* q):p(q){if(p)++p->count;}
    Handle(const Handle& r):p(r.p){if(p)++p->count;}
    ~Handle();
};
struct Heap:clean_heap::Heap { Byte pending,active,pad[2];Array<Handle> listeners; };
using clean_slots::World;
using clean_slots::Primary;
typedef clean_slots::AlternateSlot Secondary;
using clean_slots::Hook;
typedef char validLayout[sizeof(World)==0x2e00&&sizeof(ListenerRecord)==20&&sizeof(Heap)==0x13c ? 1 : -1];
extern "C" {
extern const U vtable_08ba956c[];

extern const U slotCallbackShift,slotCallbackCode;
void freeObject(Byte*);
void* reserveObject(U);
void* reserveArray(U);
void initArray(void*,U,U,void* (*)(void*));
void* initPrimary(void*);
void* initSecondary(void*);
void* initHook(void*);
void* initWorldListener(ListenerRecord*,const Callback*,Owner*);
void growListeners(Array<Handle>*,Handle*,const Handle&,const Kind&,U,Byte);
void resetSelected(World*);
}
}
#include "../vectors/placement.hpp"
#endif
