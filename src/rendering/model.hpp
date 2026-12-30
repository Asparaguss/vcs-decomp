#ifndef VCS_MODEL_LAYOUT
#define VCS_MODEL_LAYOUT
// Scene data in the 32-bit US game.
namespace original {
typedef unsigned U;
struct Camera { unsigned char prefix[0x7a8]; float scale; };
struct Model {
    unsigned char prefix[0x28];
    U* models;
    float ranges[3];
    unsigned char count,pad;
    unsigned short flags;
};
typedef char validLayout[sizeof(Model)==60 ? 1 : -1];
extern "C" Camera sceneCamera;
}
#endif
