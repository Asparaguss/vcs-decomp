// US VCS. Reconstruction candidate for 0x886cee0 (matchJointId).
typedef unsigned U;
typedef unsigned char Byte;
namespace clean_cycle_action {
struct MotionFrame { Byte base[16]; void* frame; U joint; };
extern MotionFrame* matchedMotionFrame;
extern "C" void matchJointId(MotionFrame* row,U id){
    if(id==row->joint)matchedMotionFrame=row;
}
}
