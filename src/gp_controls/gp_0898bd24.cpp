#include "../controller/pad.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
using clean_cycle_action::D_08bade60;
extern "C" int jumpPressed(clean_cycle_action::Pad* p0)
{
    if (D_08bade60) {
        bool pressed = p0->current.altDown != 0 && p0->previous.altDown == 0;
        return pressed;
    }
    bool pressed = p0->current.down != 0 && p0->previous.down == 0;
    return pressed;
}
