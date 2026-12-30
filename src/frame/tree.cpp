#include "frame.hpp"
struct Axis { float x,y,z; };
struct Transform { float elements[16]; };
namespace clean_atomic {struct Level;}
using clean_atomic::Level;
typedef Level* (*LevelVisitor)(Level*,int);
typedef RenderFrame* (*FrameVisitor)(RenderFrame*,void*);
extern "C" {
RenderFrame* markFrame(RenderFrame*);
void freeArray(Byte*);
void* combineMatrix(void*,const Transform*,int);
void* rotateMatrix(void*,const Axis*,float,int);
void* scaleMatrix(void*,const Axis*,int);

RenderFrame* visitChildren(RenderFrame* frame,FrameVisitor f,void* context){
    RenderFrame* child=frame->child;
    while(child){
        RenderFrame* current=child;
        child=current->sibling;
        if(!f(current,context))return frame;
    }
    return frame;
}
RenderFrame* visitLevels(RenderFrame* frame,LevelVisitor f,int mask){
    FrameLink* end=&frame->attached;
    FrameLink* node=frame->attached.next;
    while(node!=end){
        Level* obj=reinterpret_cast<Level*>(reinterpret_cast<Byte*>(node)-(unsigned)&((AttachedObject*)0)->link);
        node=node->next;
        if(!f(obj,mask))return frame;
    }
    return frame;
}

void setFrameRoot(RenderFrame* frame,RenderFrame* root){
    frame->root=root;
    RenderFrame* p=frame->child;
    while(p){
        setFrameRoot(p,root);
        p=p->sibling;
    }
}

RenderFrame* unlinkFrame(RenderFrame* frame){
    RenderFrame* parent=frame->parent;
    RenderFrame* p=parent->child;
    if(p==frame)parent->child=frame->sibling;
    else{
        while(p->sibling!=frame)p=p->sibling;
        p->sibling=frame->sibling;
    }
    frame->parent=0;
    frame->sibling=0;
    frame->root=frame;
    markFrame(frame);
    return frame;
}

RenderFrame* attachFrame(RenderFrame* parent,RenderFrame* frame){
    if(frame->parent)unlinkFrame(frame);
    frame->sibling=parent->child;
    parent->child=frame;
    frame->parent=parent;
    frame->root=parent->root;
    markFrame(frame);
    return parent;
}

RenderFrame* transformFrame(RenderFrame* frame,const Transform* matrix,int mode){
    combineMatrix(frame->matrices,matrix,mode);
    markFrame(frame);
    return frame;
}
RenderFrame* rotateFrame(RenderFrame* frame,const Axis* axis,float degrees,int mode){
    rotateMatrix(frame->matrices,axis,degrees,mode);
    markFrame(frame);
    return frame;
}
RenderFrame* scaleFrame(RenderFrame* frame,const Axis* scale,int mode){
    scaleMatrix(frame->matrices,scale,mode);
    markFrame(frame);
    return frame;
}

int releaseFrameTree(FrameTree* tree){
    freeArray(static_cast<Byte*>(tree->transforms));
    freeArray(reinterpret_cast<Byte*>(tree->rows));
    freeArray(reinterpret_cast<Byte*>(tree));
    return 0;
}
}
