#include "../controller/pad.hpp"
typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
using clean_cycle_action::D_08bade60;
extern "C" int leaf_0898bdd4(clean_cycle_action::Pad* p0)
{
    if (D_08bade60) {
        bool pressed = p0->current.altRight != 0 && p0->previous.altRight == 0;
        return pressed;
    }
    bool pressed = p0->current.right != 0 && p0->previous.right == 0;
    return pressed;
}
