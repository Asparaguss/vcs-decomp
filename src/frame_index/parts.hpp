#ifndef VCS_FRAME_INDEX_HPP
#define VCS_FRAME_INDEX_HPP
#include "../frame/frame.hpp"
namespace clean_frame {
struct ModelRoot {unsigned layout;RenderFrame* frame;};
struct ColorSelection {Byte gap[4];signed char first,second;};
struct EntityBase {
    Byte prefix[0x50];
    ModelRoot* root;
    Byte rest[0x22c-0x54];
    Byte first,second,unknown[7],kind;
};
extern "C" {
void applyVehicleModel(EntityBase*,int);
void collectFrameParts(ModelRoot*,RenderFrame**);
}
}
#endif
