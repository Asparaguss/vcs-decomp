typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
namespace short_gp_views {
struct StateCounter {
    B pad0[0x8e4];
    U state;
};
typedef char SizeStateCounter[sizeof(StateCounter)==0x8e8 ? 1 : -1];
}
using short_gp_views::StateCounter;
extern "C" {
extern U D_08bb4010;
}
extern "C" void leaf_08911320(StateCounter* p0, U p1)
{
    if (p1 == p0->state)
        return;
    if (p1 == 2)
        ++D_08bb4010;
    else if (p0->state == 2)
        --D_08bb4010;
    p0->state = p1;
}
