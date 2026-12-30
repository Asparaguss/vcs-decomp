#include "../controller/pad.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
using clean_cycle_action::D_08bade60;
extern "C" int leaf_0898bd7c(clean_cycle_action::Pad* p0)
{
    if (D_08bade60) {
        bool pressed = p0->current.altLeft != 0 && p0->previous.altLeft == 0;
        return pressed;
    }
    bool pressed = p0->current.left != 0 && p0->previous.left == 0;
    return pressed;
}
