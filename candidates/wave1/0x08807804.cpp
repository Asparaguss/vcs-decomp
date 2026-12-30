#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
U scriptMemoryLimit(State* state)
{
    return state->memory->threshold>>10;
}
}
}
