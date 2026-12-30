#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
void pushScriptNil(State* state)
{
    state->top->type=0;
    ++state->top;
}
}
}
