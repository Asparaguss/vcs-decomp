typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
namespace short_gp_views {
struct Countdowns {
    H index;
    B pad1[0x102];
    float remaining[32];
};
typedef char SizeCountdowns[sizeof(Countdowns)==0x184 ? 1 : -1];
}
using short_gp_views::Countdowns;
extern "C" {
extern float D_08bb3b5c;
}
extern "C" void leaf_08a77584(Countdowns* p0)
{
    for (H i = 0; i < 32; ++i) {
        if (p0->remaining[i] <= 0.0f) {
            p0->index = i;
            return;
        }
        if (p0->remaining[i] <= D_08bb3b5c) {
            p0->remaining[i] = 0.0f;
            p0->index = i;
            return;
        }
        p0->remaining[i] -= D_08bb3b5c;
    }
}
