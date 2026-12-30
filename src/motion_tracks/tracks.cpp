#include "../actions_core/actions.hpp"
#include "../collision/collision_exact.hpp"
namespace clean_cycle_action {
using clean_actions::Animation;
using clean_actions::MotionTrack;
using clean_actions::MotionKey;
using clean_actions::Byte;
using clean_heap::Heap;
using clean_heap::mainHeap;
using vcs::clean_collision::collisionHeap;
using vcs::clean_collision::releaseImage;
using vcs::clean_collision::retainField;
using vcs::clean_collision::forgetField;
inline int onHeap(void* p){
    return reinterpret_cast<unsigned>(p)-reinterpret_cast<unsigned>(collisionHeap.first)<collisionHeap.capacity;
}
extern "C" {
void* allocateAligned(Heap*,unsigned,unsigned);
void empty_0887f7e8(void*);
void allocateMotionTracks(Animation*,int);
void resetMotionTrack(MotionTrack*);
void dropMotionTrack(MotionTrack*);
MotionTrack* copyMotionTrack(MotionTrack*,MotionTrack*);
void setPrimaryTrack(MotionTrack*,MotionKey*);
void setAlternateTrack(MotionTrack*,MotionKey*);

void copyMotionData(Animation* dest,Animation* source){
    dest->info=source->info;
    dest->count=source->count;
    dest->flags=source->flags;
    dest->index=source->index;
    dest->group=source->group;
    allocateMotionTracks(dest,dest->count);
    for(int i=0;i<dest->count;++i){
        copyMotionTrack(&dest->tracks[i],&source->tracks[i]);
        dest->tracks[i].owner=dest;
    }
}

void allocateMotionTracks(Animation* clip,int count){
    clip->tracks=static_cast<MotionTrack*>(allocateAligned(&mainHeap,count*sizeof(MotionTrack),64));
    for(int i=0;i<count;++i)resetMotionTrack(&clip->tracks[i]);
}

void releaseMotionTracks(Animation* clip){
    if(clip->tracks){
        for(int i=0;i<clip->count;++i)dropMotionTrack(&clip->tracks[i]);
        releaseImage(&mainHeap,clip->tracks);
    }
}

MotionTrack* copyMotionTrack(MotionTrack* dest,MotionTrack* source){
    dest->first=source->first;
    dest->second=source->second;
    dest->current=source->current;
    dest->next=source->next;
    dest->fraction=source->fraction;
    dest->owner=source->owner;
    setPrimaryTrack(dest,source->primary);
    setAlternateTrack(dest,source->alternate);
    return dest;
}

void resetMotionTrack(MotionTrack* t){
    t->owner=0;
    t->primary=0;
    t->alternate=0;
    t->fraction=0.0f;
    t->next=-1;
    t->current=-1;
}

void dropMotionTrack(MotionTrack* t){
    if(onHeap(t->primary))forgetField(&t->primary,0);
    if(onHeap(t->alternate))forgetField(&t->alternate,0);
}

void setPrimaryTrack(MotionTrack* t,MotionKey* key){
    if(onHeap(t->primary))forgetField(&t->primary,0);
    t->primary=key;
    retainField(&t->primary,0,1);
    empty_0887f7e8(&t->primary);
}

MotionKey* residentTrack(MotionTrack* t){
    if(t->owner->has(0x8000)){
        empty_0887f7e8(&t->alternate);
        return t->alternate;
    }
    empty_0887f7e8(&t->primary);
    return t->primary;
}

void setAlternateTrack(MotionTrack* t,MotionKey* key){
    if(onHeap(t->alternate))forgetField(&t->alternate,0);
    t->alternate=key;
    retainField(&t->alternate,0,1);
    empty_0887f7e8(&t->alternate);
}
}
}
