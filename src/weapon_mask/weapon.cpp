#include "../actions_core/actions.hpp"
namespace clean_actions {
extern "C" {
    extern Mask weaponBit,weaponFilter;
// 0881e094. These 64-bit masks occupy two consecutive GP words each.
bool weaponClassAllowed(Actions*,Weapon* w)
{
    return (weaponBit<<Mask(w->kind))&weaponFilter;
}
}
}
