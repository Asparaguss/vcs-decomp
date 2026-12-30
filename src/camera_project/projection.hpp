#ifndef VCS_CAMERA_PROJECTION_HPP
#define VCS_CAMERA_PROJECTION_HPP
#include "../frame/frame.hpp"
#include "../radar_lists/cursor.hpp"
namespace clean_projection {
using clean_mesh::Word;
using clean_mesh::Cursor;
struct ViewPair {float x,y;};
struct Camera {
    Byte type,subtype,flags,changes;
    RenderFrame* frame;
    Byte prefix[24];
    FrameMatrix view;
    ViewPair window,reciprocal,offset;
    float nearClip,farClip,fogDistance;
    Byte tail[12];
};
typedef char validProjection[sizeof(Camera)==144?1:-1];
}
#endif
