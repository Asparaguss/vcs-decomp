typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
namespace short_gp_views {
struct ModeState {
    B pad0[0x550];
    U mode;
};
typedef char SizeModeState[sizeof(ModeState)==0x554 ? 1 : -1];
}
using short_gp_views::ModeState;
extern "C" {
extern B D_08bb1950;
}
extern "C" int leaf_08911750(const ModeState* p0)
{
    if (D_08bb1950)
        return 1;
    if (p0->mode == 7 || p0->mode == 8 || p0->mode == 9 || p0->mode == 12 || p0->mode == 13 || p0->mode == 15)
        return 1;
    return 0;
}
