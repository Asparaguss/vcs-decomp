#include "../frame/frame.hpp"

namespace clean_frame {
extern "C" {
int releaseFrameTree(FrameTree*);
RenderFrame* unlinkFrame(RenderFrame*);
void freeObject(Byte*);
RenderFrame* copyFrameBranch(RenderFrame*,RenderFrame*);
RenderFrame* markFrame(RenderFrame*);
void setFrameRoot(RenderFrame*,RenderFrame*);

void clearFrameTree(RenderFrame* frame){
    if(frame->tree){
        FrameTree* tree=frame->tree;
        for(int i=0;i<tree->count;i++)tree->rows[i].frame=0;
        if(tree->owner==frame)releaseFrameTree(tree);
    }
}

int destroyFrame(RenderFrame* frame){
    if(frame->tree){
        FrameTree* tree=frame->tree;
        for(int i=0;i<tree->count;i++)tree->rows[i].frame=0;
        if(tree->owner==frame)releaseFrameTree(tree);
    }
    if(frame->parent)unlinkFrame(frame);
    RenderFrame* child=frame->child;
    while(child){
        child->parent=0;
        child=child->sibling;
    }
    FrameLink* node=frame->attached.next;
    FrameLink* end=&frame->attached;
    while(node!=end){
        AttachedObject* obj=reinterpret_cast<AttachedObject*>(reinterpret_cast<Byte*>(node)-(unsigned)&((AttachedObject*)0)->link);
        obj->parent=0;
        node=node->next;
    }
    freeObject(reinterpret_cast<Byte*>(frame));
    return 1;
}

void releaseOwnedFrame(RenderFrame* frame){
    clearFrameTree(frame);
    freeObject(reinterpret_cast<Byte*>(frame));
}

void releaseFrameChildren(RenderFrame* frame){
    if(frame){
        RenderFrame* child=frame->child;
        while(child){
            RenderFrame* next=child->sibling;
            releaseFrameChildren(child);
            child=next;
        }
        releaseOwnedFrame(frame);
    }
}

int releaseFrameHierarchy(RenderFrame* frame){
    releaseFrameChildren(frame);
    return 1;
}

RenderFrame* cloneFrameHierarchy(RenderFrame* frame){
    RenderFrame* root=copyFrameBranch(frame,0);
    if(root){
        root->changes&=~1;
        markFrame(root);
    }
    return root;
}

void refreshFrameRoot(RenderFrame* frame){
    if(frame->parent)setFrameRoot(frame,frame->parent->root);
    else setFrameRoot(frame,frame);
}

int frameIsDirty(const RenderFrame* frame){
    return frame->root->changes&1;
}
}
}
