#include "../motion_groups/group.hpp"
namespace clean_cycle_action {
extern "C" {
void copyMotionData(Animation*,Animation*);
void disposeMotion(Animation*,int);
void clearHooks(void*,unsigned,unsigned,void (*)(void*,unsigned),unsigned,unsigned);

MotionGroup* initMotionGroup(MotionGroup* group){
    group->bank=0;
    group->entries=0;
    int kind=-1;
    group->count=0;
    group->kind=kind;
    return group;
}

void dispose_088e25c4(void* data){
    MotionGroup* group=static_cast<MotionGroup*>(data);
    if(group->entries){
        clearHooks(group->entries,~0u,sizeof(MotionAsset),reinterpret_cast<void (*)(void*,unsigned)>(disposeMotion),1,0);
        group->entries=0;
        group->count=0;
        group->bank=0;
    }
}

Animation* cloneAnimation(Animation* dest,Animation* source){
    reinterpret_cast<MotionAsset*>(dest)->values.weight=0.0f;
    dest->weightRate=1.0f;
    dest->pending=0;
    dest->tracks=0;
    dest->speed=0.0f;
    dest->elapsed=0.0f;
    reinterpret_cast<MotionAsset*>(dest)->values.step=1.0f;
    reinterpret_cast<MotionAsset*>(dest)->event=0;
    dest->next=0;
    dest->previous=0;
    copyMotionData(dest,source);
    return dest;
}

void onAnimationDelete(Animation* clip,EndAction fn,Jump* data){
    MotionAsset* record=reinterpret_cast<MotionAsset*>(clip);
    record->event=2;
    record->callback=fn;
    record->data=data;
}

Animation* motionByIndex(MotionGroup* group,int id){
    if(!modelManager)initModelManager();
    int k=group->kind;
    SetTable* table=reinterpret_cast<SetManager*>(modelManager)->table;
    MotionRange* range=&table->ranges[k];
    int first=range->first;
    return &group->entries[id-first].clip;
}
}
}
