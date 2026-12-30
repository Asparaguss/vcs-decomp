#include "../motion_list/list.hpp"
#include "../clump_list/clump.hpp"
namespace clean_cycle_action {
using clean_clump::Clump;
typedef RenderFrame* (*FrameVisitor)(RenderFrame*,void*);
struct Position {float x,y,z;};
struct FrameRow {
    signed char flags;
    Byte extra[3];
    Position translation;
    void* pose;
    int joint;
};
typedef char validFrameRow[sizeof(FrameRow)==sizeof(MotionFrame) ? 1 : -1];
extern "C" {
unsigned readWord_089452fc(const unsigned*);
void* reserveObject(unsigned);

void resizeClumpTracks(MotionList*,int);
void visitMotionFrames(MotionList*,FrameTest,unsigned);
MotionList* initClumpTracks(MotionList*);
int hasAnimation(Object*);
FrameTree* firstLevelTree(Object*);
RenderFrame* visitChildren(RenderFrame*,FrameVisitor,void*);
int findFrameRow(FrameTree*,int);
int jointForSlot(int);
void prepareRigidRow(MotionFrame*,unsigned);
void mapSkinnedMotion(Object*);

void allocateMotionList(Object* clump){
    MotionList* list=0;
    MotionList* storage=static_cast<MotionList*>(reserveObject(sizeof(MotionList)));
    if(storage){
        initClumpTracks(storage);
        list=storage;
    }
    reinterpret_cast<MotionClump*>(clump)->list=list;
}

void indexRigidMotion(MotionFrame* row,unsigned context){
    unsigned index=readWord_089452fc(static_cast<unsigned*>(row->frame));
    reinterpret_cast<MotionFrame**>(context)[index]=row;
}

void indexSkinnedMotion(Object* clump,MotionFrame** output){
    MotionList* list=listOf(clump);
    FrameTree* tree=firstLevelTree(clump);
    for(int i=1;i<18;++i){
        int index=findFrameRow(tree,jointForSlot(i));
        output[i]=&list->rows[index];
    }
}

void indexMotion(Object* clump,MotionFrame** output){
    MotionList* list=listOf(clump);
    if(hasAnimation(clump))indexSkinnedMotion(clump,output);
    else visitMotionFrames(list,indexRigidMotion,reinterpret_cast<unsigned>(output));
}

RenderFrame* countChildMotion(RenderFrame* frame,void* context){
    ++*static_cast<int*>(context);
    visitChildren(frame,countChildMotion,context);
    return frame;
}

RenderFrame* collectChildMotion(RenderFrame* frame,void* context){
    MotionFrame** out=static_cast<MotionFrame**>(context);
    (*out)->frame=frame;
    ++*out;
    visitChildren(frame,collectChildMotion,context);
    return frame;
}

void mapRigidMotion(Object* clump){
    int count=0;
    allocateMotionList(clump);
    RenderFrame* root=static_cast<RenderFrame*>(reinterpret_cast<Clump*>(clump)->header.frame);
    MotionList* list=listOf(clump);
    visitChildren(root,countChildMotion,&count);
    resizeClumpTracks(list,count);
    MotionFrame* rows=list->rows;
    visitChildren(root,collectChildMotion,&rows);
    visitMotionFrames(list,prepareRigidRow,0);
    reinterpret_cast<FrameRow*>(list->rows)->flags|=8;
}

void mapClumpMotion(Object* clump){
    if(hasAnimation(clump))mapSkinnedMotion(clump);
    else mapRigidMotion(clump);
}

void setMotionSpeed(Object* clump,unsigned mask,float speed){
    Animation* clip=listOf(clump)->first;
    while(clip){
        Animation* next=clip->next;
        if(!mask || clip->has(mask))clip->speed=speed;
        clip=next;
    }
}

void setMotionSpeedExcept(Object* clump,unsigned mask,unsigned exclude,float speed){
    Animation* clip=listOf(clump)->first;
    while(clip){
        Animation* next=clip->next;
        if((!mask || clip->has(mask)) && (!exclude || !clip->has(exclude)))clip->speed=speed;
        clip=next;
    }
}
}
}
