#include "../frame/frame.hpp"

namespace clean_frame {
struct FramePose {
    unsigned header[2];
    float qx,qy,qz,qw;
    float x,y,z;
};
struct FrameAnimation {
    unsigned reserved;
    int count;
    unsigned flags;
    float duration;
    FramePose* poses;
};
typedef char validFrameAnimation[sizeof(FramePose)==36 && sizeof(FrameAnimation)==20 ? 1 : -1];
extern "C" {
void* reserveArray(unsigned);
void* fillBytes(void*,int,unsigned);

FrameTree* createFrameTree(int count,const int* rowFlags,const int* ids,unsigned flags){
    FrameTree* tree=static_cast<FrameTree*>(reserveArray(sizeof(FrameTree)+count*sizeof(FramePose)));
    fillBytes(tree,0,sizeof(FrameTree));
    tree->flags=flags;
    tree->count=count;
    tree->owner=0;
    if(!(flags&2))tree->transforms=reserveArray(count*sizeof(FrameMatrix));
    else tree->transforms=0;
    tree->rows=static_cast<AttachmentRow*>(reserveArray(count*sizeof(AttachmentRow)));
    for(int i=0;i<count;i++){
        tree->rows[i].frame=0;
        if(ids)tree->rows[i].id=ids[i];
        tree->rows[i].index=i;
        if(rowFlags)tree->rows[i].flags=rowFlags[i];
        FramePose& pose=reinterpret_cast<FramePose*>(tree+1)[i];
        pose.qx=0;
        pose.qy=0;
        pose.qz=0;
        pose.qw=1;
        pose.x=pose.y=pose.z=0;
    }
    return tree;
}

FrameAnimation* createFrameAnimation(int type,int count,unsigned flags,float duration){
    FrameAnimation* animation=static_cast<FrameAnimation*>(reserveArray(sizeof(FrameAnimation)+count*sizeof(FramePose)));
    animation->count=count;
    animation->duration=duration;
    animation->flags=flags;
    animation->poses=reinterpret_cast<FramePose*>(animation+1);
    return animation;
}
}
}
