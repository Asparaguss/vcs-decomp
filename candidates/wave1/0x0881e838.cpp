#include "../../src/actions_core/actions.hpp"
using namespace clean_actions;
extern "C" void recoverMeter(State* self, Actor* who) {
    int code = self->code();
    Set* set = setForActor(actionTable->rules + code, who);
    float add, m;
    if (set->rate > 0.f) { m = self->meter; add = 0.f; } else { add = D_08bb3b5c * 0.005f; m = *(float*)self; }
    float value = m / 255.f + add;
    if (value > 1.f) value = 1.f;
    self->meter = value * 255.f;
}
