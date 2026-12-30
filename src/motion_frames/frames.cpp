#include "../motion_list/list.hpp"
#include "../collision/collision_exact.hpp"
namespace clean_cycle_action {
using clean_heap::mainHeap;
using vcs::clean_collision::releaseImage;
struct FrameName { Byte base[0xa8]; const char* name; };
extern "C" {
extern MotionFrame* matchedMotionFrame;
extern char emptyMotionName;
unsigned nameKey(const char*);
const char* jointLabel(unsigned);
const char* getMotionFrameName(void*);
void* reserveArray(unsigned);
int hasAnimation(Object*);
void matchJointId(MotionFrame*,unsigned);
void visitMotionFrames(MotionList*,FrameTest,unsigned);

MotionList* initClumpTracks(MotionList* list){
    list->count=0;
    list->extra=0;
    list->rows=0;
    list->first=0;
    list->previous=0;
    return list;
}

void resizeClumpTracks(MotionList* list,int count){
    if(list->rows)releaseImage(&mainHeap,list->rows);
    list->rows=static_cast<MotionFrame*>(reserveArray(count*sizeof(MotionFrame)));
    list->count=count;
}

void visitMotionFrames(MotionList* list,FrameTest visitor,unsigned key){
    for(int i=0;i<list->count;++i)visitor(&list->rows[i],key);
}

const char* getMotionFrameName(void* data){
    const char* name=static_cast<FrameName*>(data)->name;
    if(name)return name;
    return &emptyMotionName;
}

void matchJointName(MotionFrame* row,unsigned key){
    const char* name=jointLabel(row->joint);
    if(!name)return;
    if(nameKey(name)!=key)return;
    matchedMotionFrame=row;
}

void matchFrameName(MotionFrame* row,unsigned key){
    if(nameKey(getMotionFrameName(row->frame))==key)matchedMotionFrame=row;
}

MotionFrame* frameByKey(Object* clump,unsigned key){
    MotionList* list=listOf(clump);
    matchedMotionFrame=0;
    if(hasAnimation(clump))visitMotionFrames(list,matchJointName,key);
    else visitMotionFrames(list,matchFrameName,key);
    return matchedMotionFrame;
}

MotionFrame* frameById(Object* clump,unsigned id){
    MotionList* list=listOf(clump);
    matchedMotionFrame=0;
    visitMotionFrames(list,matchJointId,id);
    return matchedMotionFrame;
}
}
}
