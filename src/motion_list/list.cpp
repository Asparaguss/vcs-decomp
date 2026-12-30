#include "../actions_core/actions.hpp"
#include "../collision/collision_exact.hpp"
namespace vcs { namespace archive {struct ModelObject;} }
namespace clean_cycle_action {
using clean_actions::Animation;
using clean_actions::Byte;
using vcs::clean_collision::escapeStreamLock;
typedef vcs::archive::ModelObject Object;
struct Jump;
struct RiderClump { Byte base[0x18]; Animation** clips; };
typedef void (*EndAction)(Animation*,Jump*);
struct EndSlot {
    Byte prefix[0x34];
    unsigned kind;
    EndAction callback;
    Jump* data;
};
typedef char validLayout[sizeof(EndSlot)==0x40 ? 1 : -1];
extern "C" {
void disposeMotion(Animation*,int);
void dropClumpAnimations(Object*,unsigned);
void seekRiderAnimation(Animation*,float);

void clearClumpAnimations(Object* self){
    dropClumpAnimations(self,0);
}

void dropClumpAnimations(Object* self,unsigned mask){
    Animation** list=reinterpret_cast<RiderClump*>(self)->clips;
    if(!list)return;
    Animation* clip=*list;
    while(clip){
        Animation* item=clip;
        clip=clip->next;
        if(!mask || item->has(mask))disposeMotion(item,3);
    }
}

Animation* findRiderAnimation(void* object,int id){
    Animation* clip=*static_cast<RiderClump*>(object)->clips;
    while(clip){
        if(clip->index==id)return clip;
        clip=clip->next;
    }
    return 0;
}

void deferMotionRelease(Animation* clip){
    if(!escapeStreamLock)disposeMotion(clip,3);
    else clip->pending=1;
}

int releasePendingMotion(Animation* clip){
    if(clip->pending){
        disposeMotion(clip,3);
        return 1;
    }
    return 0;
}

void synchronizeMotion(Animation* dest,Animation* source){
    seekRiderAnimation(dest,source->elapsed/source->info->length*dest->info->length);
}

void setMotionRates(Animation* clip,float weightRate,float speed){
    clip->weightRate=weightRate;
    clip->speed=speed;
}

void startMotion(Animation* clip,float time){
    clip->flags|=1;
    seekRiderAnimation(clip,time);
}

void onAnimationEnd(Animation* clip,EndAction fn,Jump* data){
    EndSlot* slot=reinterpret_cast<EndSlot*>(clip);
    slot->kind=1;
    slot->callback=fn;
    slot->data=data;
}
}
}
