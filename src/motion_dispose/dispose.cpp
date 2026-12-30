#include "../actions_core/actions.hpp"
namespace clean_cycle_action {
using clean_actions::Animation;
using clean_actions::Byte;
extern "C" {
void freeObject(Byte*);
void releaseMotionTracks(Animation*);

void disposeMotion(Animation* clip,int mode){
    if(clip){
        releaseMotionTracks(clip);
        if(clip->previous)clip->previous->next=clip->next;
        if(clip->next)clip->next->previous=clip->previous;
        clip->next=0;
        clip->previous=0;
        if(mode&1)freeObject(reinterpret_cast<Byte*>(clip));
    }
}
}
}
