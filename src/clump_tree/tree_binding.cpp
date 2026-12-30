#include "../clump_list/clump.hpp"
namespace clean_frame { struct FrameAnimation; }
namespace clean_clump {
using clean_frame::FrameAnimation;
using clean_atomic::readWord_08968f88;
typedef RenderFrame* (*FrameVisitor)(RenderFrame*,void*);
struct Model { Byte prefix[40]; Object* clump; };
extern "C" {
unsigned readWord_089694f8(const unsigned*);
unsigned readWord_0896950c(const unsigned*);
RenderFrame* visitChildren(RenderFrame*,FrameVisitor,void*);
Object* firstLevelVisitor(Object*,int);
Object* cloneActorClump(Object*,int);
Object* bindEachTree(Object*,int);
FrameAnimation* makeRestAnimation(FrameTree*);
int bindFrameAnimation(FrameTree*,FrameAnimation*);
Level* firstModelLevel(Object*);
int hasAnimation(Object*);
FrameTree* clumpTree(Object*);

Level* firstModelLevel(Object* self){
    Level* level=0;
    visitModelObjects(self,firstLevelVisitor,reinterpret_cast<int>(&level));
    return level;
}

int hasAnimation(Object* self){
    Level* level=firstModelLevel(self);
    if(level)return readWord_08968f88(reinterpret_cast<const unsigned*>(level->geometry))!=0;
    return 0;
}

Object* findLevelTree(Object* level,int context){
    *reinterpret_cast<unsigned*>(context)=readWord_0896950c(reinterpret_cast<const unsigned*>(level));
    return 0;
}

FrameTree* firstLevelTree(Object* self){
    FrameTree* tree=0;
    visitModelObjects(self,findLevelTree,reinterpret_cast<int>(&tree));
    return tree;
}

RenderFrame* findChildTree(RenderFrame* frame,void* context){
    FrameTree* tree=reinterpret_cast<FrameTree*>(readWord_089694f8(reinterpret_cast<const unsigned*>(frame)));
    if(!tree){
        visitChildren(frame,findChildTree,context);
        return frame;
    }
    *static_cast<FrameTree**>(context)=tree;
    return 0;
}

FrameTree* clumpTree(Object* self){
    FrameTree* tree=0;
    RenderFrame* root=static_cast<RenderFrame*>(reinterpret_cast<Clump*>(self)->header.frame);
    tree=reinterpret_cast<FrameTree*>(readWord_089694f8(reinterpret_cast<const unsigned*>(root)));
    if(!tree)visitChildren(root,findChildTree,&tree);
    return tree;
}

Object* attachAnimationTree(Model* model){
    Object* source=model->clump;
    if(!source)return 0;
    Object* clone=cloneActorClump(source,0);
    if(hasAnimation(clone)){
        FrameTree* tree=clumpTree(clone);
        // bindEachTree returns null and ends this traversal at the first level.
        visitModelObjects(clone,bindEachTree,reinterpret_cast<int>(tree));
        bindFrameAnimation(tree,makeRestAnimation(tree));
        tree->flags=0x3000;
    }
    return clone;
}
}
}
