#ifndef VCS_CLEAN_MERGE_PASSES_HPP
#define VCS_CLEAN_MERGE_PASSES_HPP
namespace clean_merge {
typedef unsigned U;
typedef unsigned char Byte;
struct Scene {
    Byte before[0x5bc];
    float offset;
    Byte mode;
};
struct View {
    U* cursor;
    U reserved[3];
    float bias;
};
enum Command {
    BlendEnable=29, DepthOffset=71, AlphaTest=219, BlendMode=223,
    BlendSource=224, BlendDestination=225, DepthWriteMask=231
};
extern "C" {
void beginPass(Scene*,View*,U);
void finishPass(Scene*,View*,U);
}
}
#endif
