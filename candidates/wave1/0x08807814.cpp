#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
U scriptMemoryUsed(State* state)
{
    return state->memory->used>>10;
}
}
}
