#include "../actions_core/actions.hpp"
namespace clean_actions {
struct ActionButtons {U up,down,held;};
struct HeldActions {float meter;Animation* clip;U low:21,history:11;};
extern "C" {
extern const U actionMask[];
bool stepAction(HeldActions* self,ActionButtons* state,int index,bool active)
{
    bool changed=false;
    U mask=actionMask[index];
    if(active){
        state->held|=1u<<index;
        if(!(self->history&mask)){
            state->down|=1u<<index;
            self->history|=mask;
            changed=true;
        }
    }else{
        if(self->history&mask){
            state->up|=1u<<index;
            changed=true;
        }
        self->history&=~mask;
    }
    return changed;
}
}
}
