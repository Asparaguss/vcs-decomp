#include "../motion_groups/group.hpp"
namespace clean_cycle_action {
extern "C" {
Animation* motionByName(MotionGroup*,const char*);
Animation* motionByIndex(MotionGroup*,int);
Animation* cloneAnimation(Animation*,Animation*);
void* reserveObject(unsigned);

Animation* cloneMotionByName(MotionGroup* group,const char* id){
    Animation* source=motionByName(group,id);
    if(source){
        Animation* result=0;
        Animation* dest=static_cast<Animation*>(reserveObject(sizeof(MotionAsset)));
        if(dest){
            cloneAnimation(dest,source);
            result=dest;
        }
        return result;
    }
    return 0;
}

Animation* cloneMotionByIndex(MotionGroup* group,int id){
    Animation* source=motionByIndex(group,id);
    if(source){
        Animation* result=0;
        Animation* dest=static_cast<Animation*>(reserveObject(sizeof(MotionAsset)));
        if(dest){
            cloneAnimation(dest,source);
            result=dest;
        }
        return result;
    }
    return 0;
}
}
}
