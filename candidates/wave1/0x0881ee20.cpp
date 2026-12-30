#include "../../src/actions_core/actions.hpp"
using namespace clean_actions;
extern "C" Byte transitionResult(State* self, Actor* actor, Set* set, bool success) {
    if(success) {
        int code = actor->state()->code();
        Actions* table = actionTable;
        Rule* r = table->rules + code;
        Byte v;
        if(r->has(8)) { Byte* d = table->defaults; v = d[10]; }
        else v = set->success;
        asm volatile("" ::: "memory");
        return v;
    }
    return set->failure;
}
