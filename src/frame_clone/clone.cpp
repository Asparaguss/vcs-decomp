#include "../frame/frame.hpp"

namespace clean_frame {
typedef int Quad __attribute__((mode(V4SF)));
extern "C" {
void* reserveObject(unsigned);
FrameTree* createFrameTree(int,const int*,const int*,unsigned);
int releaseFrameHierarchy(RenderFrame*);

RenderFrame* copyFrameBranch(RenderFrame* source,RenderFrame* root){
    RenderFrame* result=0;
    RenderFrame* storage=static_cast<RenderFrame*>(reserveObject(sizeof(RenderFrame)));
    if(storage){
        storage->type=0;
        storage->flags=storage->changes=0;
        FrameLink* sentinel=&storage->attached;
        storage->parent=0;
        storage->attached.next=storage->attached.previous=sentinel;
        result=storage;
    }
    RenderFrame* out=result;
    if(!root)root=out;
    out->type=source->type;
    out->flags=source->flags;
    out->changes=source->changes;
    out->attached=source->attached;
    out->matrices[0]=source->matrices[0];
    out->matrices[1]=source->matrices[1];
    out->child=source->child;
    out->sibling=source->sibling;
    out->root=source->root;
    out->tag=source->tag;
    out->id=source->id;
    out->tree=source->tree;
    out->extra[0]=source->extra[0];
    out->extra[1]=source->extra[1];
    out->attached.next=out->attached.previous=&out->attached;
    out->parent=0;
    const Quad* src=reinterpret_cast<const Quad*>(&source->matrices[0]);
    volatile Quad* dst=reinterpret_cast<volatile Quad*>(&out->matrices[0]);
    Quad a=src[0],b=src[1],c=src[2],d=src[3];
    dst[0]=a;
    dst[1]=b;
    dst[2]=c;
    dst[3]=d;
    out->child=0;
    out->sibling=0;
    out->root=root;
    source->root=out;
    RenderFrame* child=source->child;
    while(child){
        RenderFrame* copy=copyFrameBranch(child,root);
        if(!copy){
            releaseFrameHierarchy(out);
            return 0;
        }
        copy->sibling=out->child;
        out->child=copy;
        copy->parent=out;
        child=child->sibling;
    }
    out->extra[0]=source->extra[0];
    out->extra[1]=source->extra[1];
    out->id=source->id;
    if(source->tree){
        FrameTree* old=source->tree;
        FrameTree* tree=createFrameTree(old->count,0,0,old->flags);
        for(int i=0;i<tree->count;i++){
            tree->rows[i].frame=0;
            tree->rows[i].flags=old->rows[i].flags;
            tree->rows[i].index=old->rows[i].index;
            tree->rows[i].id=old->rows[i].id;
        }
        out->tree=tree;
        tree->owner=out;
    }
    return result;
}
}
}
