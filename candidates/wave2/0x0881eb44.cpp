#include "../../src/actions_core/actions.hpp"
using namespace clean_actions;
static inline __attribute__((section(".data"))) Rule* localRule(int i){return actionTable->rules+i;}
extern "C" bool syncActionTarget(State* self, Actor* actor, Actor* who) {
bool ok=true;
    Actor* target=self->target;
    if(target && target->isActor()){
        if(actionTable->rules[self->id].partner!=255){
            State* other=target->state();
            if(self->has(0x400)){
                if(canPairActors(self,who,target))ok=true;
                else { unlinkActors(self,who,false); ok=false; }
            } else ok=true;
            if(ok && other->code()==actionTable->rules[self->id].partner)ok=false;
            if(ok)other->change(Byte(localRule(self->id)->partner),target,4,true,who,false);
        }
    }
    return true;
}
