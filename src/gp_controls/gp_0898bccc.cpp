#include "../controller/pad.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
using clean_cycle_action::D_08bade60;
extern "C" int leaf_0898bccc(clean_cycle_action::Pad* p0)
{
    if (D_08bade60) {
        bool pressed = p0->current.altUp != 0 && p0->previous.altUp == 0;
        return pressed;
    }
    bool pressed = p0->current.up != 0 && p0->previous.up == 0;
    return pressed;
}
