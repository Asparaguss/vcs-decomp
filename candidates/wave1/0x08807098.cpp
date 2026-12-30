#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
void pushScriptBoolean(State* state,int value)
{
    Value* slot=state->top;
    bool flag=value!=0;
    slot->type=1;
    slot->data.bits=flag;
    ++state->top;
}
}
}
