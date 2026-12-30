#include "../motion_list/list.hpp"
namespace clean_images {
struct ModelManager;
extern "C" {
extern ModelManager* modelManager;
void initModelManager();
}
}
namespace clean_cycle_action {
using clean_images::initModelManager;
using clean_images::modelManager;
struct AnimationCache { Byte prefix[0x10150]; MotionKey* jointSix; };
struct ManagerView { Byte prefix[8]; AnimationCache* table; };
inline AnimationCache* animationTable(){
    if(!modelManager)initModelManager();
    return reinterpret_cast<ManagerView*>(modelManager)->table;
}
extern "C" {
void allocateMotionTracks(Animation*,int);
MotionFrame* frameByKey(Object*,unsigned);
MotionFrame* frameById(Object*,unsigned);
void setPrimaryTrack(MotionTrack*,MotionKey*);
void setAlternateTrack(MotionTrack*,MotionKey*);

void bindMotionTracks(Animation* clip,Object* clump,AnimationInfo* info,Byte allowSingle,Byte raw){
    MotionList* list=listOf(clump);
    clip->count=list->count;
    allocateMotionTracks(clip,clip->count);
    for(int i=0;i<clip->count;++i)clip->tracks[i].owner=clip;
    clip->info=info;
    for(int i=0;i<info->count;++i){
        MotionKey* key=&info->keys[i];
        MotionFrame* row;
        MotionFrame* mirror;
        if(key->tagged()){
            int id=Byte(key->joint);
            row=frameById(clump,id);
            if((id>=21 && id<=25) || (id>=41 && id<=43))id+=10;
            else if((id>=31 && id<=35) || (id>=51 && id<=53))id-=10;
            if(id==6 && row && !animationTable()->jointSix)animationTable()->jointSix=key;
            mirror=frameById(clump,id);
        }else{
            row=frameByKey(clump,key->name);
            mirror=row;
        }
        if(row && (mirror || allowSingle)){
            int index=row-list->rows;
            if(key->count>0)setPrimaryTrack(&clip->tracks[index],key);
            if(mirror){
                int alternate=mirror-list->rows;
                if(key->count>0)setAlternateTrack(&clip->tracks[alternate],key);
            }
        }
    }
    if(!allowSingle && animationTable()->jointSix){
        MotionFrame* row=frameById(clump,6);
        if(row){
            MotionTrack* track=&clip->tracks[row-list->rows];
            if(track && !track->primary){
                if(!raw)setPrimaryTrack(track,animationTable()->jointSix);
                else track->primary=animationTable()->jointSix;
            }
        }
    }
}
}
}
