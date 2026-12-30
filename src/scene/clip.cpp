#include "scene_objects.hpp"
#include "../motion_groups/group.hpp"
namespace clean_scene {
using clean_actions::Animation;
using clean_cycle_action::MotionGroup;
using clean_cycle_action::MotionList;
using clean_cycle_action::MotionClump;
typedef char groupSize[sizeof(Bindings)==sizeof(MotionGroup)?1:-1];
extern "C" {
Animation* cloneMotionByName(MotionGroup*,const char*);
void setClipTime(Animation*,float);
}
extern "C" void bindSceneClip(Scene* self,const char* name,Actor* actor)
{
    MotionClump* clump=static_cast<MotionClump*>(actor->instance);
    Animation* clip=cloneMotionByName(reinterpret_cast<MotionGroup*>(&self->bindings),name);
    setClipTime(clip,0);
    clip->flags|=0x40;
    clip->flags&=~1;
    MotionList* list=clump->list;
    if(list->first)list->first->previous=clip;
    clip->next=list->first;
    clip->previous=reinterpret_cast<Animation*>(list);
    list->first=clip;
}
}
