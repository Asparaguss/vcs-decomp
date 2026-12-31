#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
void pushScriptNumber(State* state,float number)
{
    Value* slot=state->top;
    slot->type=3;
    slot->data.number=number;
    ++state->top;
}
}
}
