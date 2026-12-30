#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
void pushScriptLightUserData(State* state,void* data)
{
    Value* slot=state->top;
    slot->type=2;
    slot->data.bits=reinterpret_cast<U>(data);
    ++state->top;
}
}
}
