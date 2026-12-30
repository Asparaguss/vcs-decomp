#ifndef VCS_MOTION_LIST_HPP
#define VCS_MOTION_LIST_HPP
#include "../actions_core/actions.hpp"

namespace vcs { namespace archive {struct ModelObject;} }
namespace clean_cycle_action {
using clean_actions::Animation;
using clean_actions::AnimationInfo;
using clean_actions::MotionTrack;
using clean_actions::MotionKey;
using clean_actions::Byte;
typedef vcs::archive::ModelObject Object;
struct MotionFrame {
    Byte base[16];
    void* frame;
    unsigned joint;
};
struct MotionList {
    Animation* first;
    Animation* previous;
    int count;
    unsigned extra;
    MotionFrame* rows;
};
struct MotionClump {
    Byte base[0x18];
    MotionList* list;
};
typedef void (*FrameTest)(MotionFrame*,unsigned);
typedef char rowSize[sizeof(MotionFrame)==24 && sizeof(MotionList)==20 ? 1 : -1];
inline MotionList* listOf(Object* clump){
    return reinterpret_cast<MotionClump*>(clump)->list;
}
}
#endif
