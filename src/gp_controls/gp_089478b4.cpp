typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
namespace short_gp_views {
struct MeterTarget {
    B pad0[0x354];
    U mode;
    B pad1[0x1f0];
    float scale;
    B pad2[0x160];
    float amount;
};
typedef char SizeMeterTarget[sizeof(MeterTarget)==0x6b0 ? 1 : -1];
struct TimedMeter {
    B pad0[0x480];
    MeterTarget* target;
    B pad1[0x7d4];
    float limit;
    B pad2[0x64];
    float value;
    B pad3[0x1c];
    U ticks;
    B pad4[0x1e];
    B flags;
};
typedef char SizeTimedMeter[sizeof(TimedMeter)==0xd04 ? 1 : -1];
}
using short_gp_views::MeterTarget;
using short_gp_views::TimedMeter;
extern "C" {
extern float D_08bb3b5c;
}
extern "C" void leaf_089478b4(TimedMeter* p0)
{
    p0->ticks -= static_cast<U>((D_08bb3b5c / 50.0f) * 1000.0f);
}
