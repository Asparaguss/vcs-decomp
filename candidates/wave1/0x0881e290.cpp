#include "../../src/actions_core/actions.hpp"
namespace clean_actions {
extern "C" {
extern Mask weaponBit;
extern Mask weaponTarget;
// 0881e290
Set* setForWeapon(Rule* r,int weapon)
{
    Mask mask=weaponBit<<Mask(weapon);
    int i;
    for(i=0;i<r->setCount;i++){
        if((r->sets[i].weapons&mask)!=weaponTarget)return r->sets+i;
    }
    return r->sets;
}
}
}
