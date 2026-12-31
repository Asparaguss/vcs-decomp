#include "../../src/actions_core/actions.hpp"
using namespace clean_actions;
static inline __attribute__((section(".data"))) void releaseRef(Actor** slot){ if(*slot)removeActorReference(*slot,slot); }
static inline __attribute__((section(".data"))) void holdRef(Actor** slot){ if(*slot)addActorReference(*slot,slot); }
extern "C" void setTargetActor(State* self, Actor* actor, Actor* target, bool flag) {
    if(self->target==target && !(self->flags&0x800))return;
    if(!target && !flag){ self->flags|=0x800; return; }
    if(target && !flag){
        self->flags&=~0x800;
        if(self->target==target)return;
    }
    prepareAction(self,actor,true);
    if(self->target)releaseRef(&self->target);
    self->target=target;
    if(*(Actor**)((char*)self+12))holdRef(&self->target);
}
