#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
void scriptSetTop(State* state,int index)
{
    if(index>=0){
        while(state->top<state->base+index)(state->top++)->type=0;
        state->top=state->base+index;
    }else{
        state->top+=index+1;
    }
}
}
}
