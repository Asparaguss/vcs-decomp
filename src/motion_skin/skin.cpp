#include "../clump_list/clump.hpp"
namespace clean_cycle_action {
using clean_clump::Object;
using clean_atomic::Level;
using clean_atomic::readWord_08968f88;
struct Position {float x,y,z;};
extern "C" {
unsigned readWord_08968f9c(const unsigned*);
unsigned readWord_089694f0(const unsigned*);
Level* firstModelLevel(Object*);
FrameTree* firstLevelTree(Object*);
Position* transformPositions(Position*,const Position*,int,const FrameMatrix*);
FrameMatrix* inverseRigid(const FrameMatrix*,FrameMatrix*);

FrameMatrix* invertTransform(FrameMatrix* out,const FrameMatrix* matrix){
    inverseRigid(matrix,out);
    return out;
}

void copySkinMatrix(FrameMatrix* out,const unsigned* skin,int i){
    const FrameMatrix* palette=reinterpret_cast<const FrameMatrix*>(readWord_089694f0(skin));
    *out=palette[i];
}

void inverseSkinMatrix(FrameMatrix* out,const unsigned* skin,int i){
    FrameMatrix value;
    copySkinMatrix(&value,skin,i);
    invertTransform(out,&value);
}

void skinOffsets(Object* clump,Position* offsets){
    if(!offsets)return;
    const unsigned* skin=reinterpret_cast<const unsigned*>(readWord_08968f88(reinterpret_cast<const unsigned*>(firstModelLevel(clump)->geometry)));
    FrameTree* tree=firstLevelTree(clump);
    // The row flags describe branches in the joint hierarchy.
    int stack[32];
    int depth=0,parent=0;
    offsets[0].x=0.0f;
    offsets[0].y=0.0f;
    offsets[0].z=0.0f;
    int count=int(readWord_08968f9c(skin));
    for(int i=1;i<count;++i){
        FrameMatrix inverse,base;
        inverseSkinMatrix(&inverse,skin,i);
        copySkinMatrix(&base,skin,parent);
        transformPositions(&offsets[i],reinterpret_cast<Position*>(&inverse.m[12]),1,&base);
        int flags=tree->rows[i].flags;
        // Save the old parent before processing a possible pop.
        if(flags&2)stack[++depth]=parent;
        if(flags&1){
            parent=stack[depth--];
            continue;
        }
        parent=i;
    }
}
}
}
