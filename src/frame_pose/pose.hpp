#ifndef CLEAN_FRAME_POSE_HPP
#define CLEAN_FRAME_POSE_HPP
#include "../hinges/vehicle_parts.hpp"
#include "../hinges/matrix.hpp"
namespace clean_part_pose {
using clean_vehicle::Byte;
using clean_vehicle::Motion;
// Six physical 48-byte records. The two stop readers only
// observe the bounds and axis. They never update the limits.
struct Limits {
    float maximum, minimum;
    Byte invert, axis;
    clean_vehicle::Half pad;
};
using clean_vehicle::Frame;
using clean_vehicle::Vector;

struct PartFrame {
    Frame head;
    Vector rows[4];
};
struct MovingPart {
    Motion motion;
    Limits hinge;
    Byte tail[4];
};
struct Pose {
    Byte prefix[0x3d0];
    MovingPart parts[6];
    Byte middle[0x538-0x4f0];
    PartFrame* lower;
    PartFrame* upper;
};
typedef char validLayout[sizeof(MovingPart)==0x30 && sizeof(PartFrame)==0x50 &&
                         sizeof(Pose)==0x540 && sizeof(Vector)==16 ? 1 : -1];
}
#endif
