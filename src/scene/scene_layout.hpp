#ifndef CLEAN_SCENE_LAYOUT_HPP
#define CLEAN_SCENE_LAYOUT_HPP
#include "../memory/allocator.hpp"
namespace clean_index {struct Archive;}
namespace clean_scene {
using namespace clean_heap;
struct Bindings {U words[5];};
struct Offset {float x,y,z,w;};
struct Removal {float x,y,z;char name[32];};
struct Effect {
    char name[32];
    int state,start,end,object;
    char target[32];
    float x,y,z,dx,dy,dz;
    Byte flagA,flagB,pad[2];
};
struct Attachment {int child,parent,part;};
struct Actor;
struct RemovedEntity;
struct Definitions {
    Byte linked[50];
    char names[50][32];
    char clips[50][32];
    int model[50];
    char labels[64][8];
    int starts[64],durations[64];
    Removal removed[50];
    RemovedEntity* removalState[50];
    Effect effects[8];
    Actor* actors[50];
    char uncompressed[8][32];
    Attachment attachments[50];
    U itemA[10],itemB[10];
};
struct Scene {
    Byte prefix[8];
    char name[9];
    Byte animation,unknown12,active,unknown14,flag15,flag16;
    Byte gap17;
    int playing;
    int stage;
    float time;
    Bindings bindings;
    clean_index::Archive* archive;
    int objects,lines,field44,removals,effects;
    int actorCount;
    Byte gap54[12];
    Offset offset;
    int uncompressed,attachments,prior;
    Byte previousFlag,pad7d[3];
    float savedA,savedB;
    int skipRemaining;
    Byte skipping,gap8d[3];
    int saved;
    Byte gap94[8];
    Byte prepared,preserve,camera,flag9f;
    Definitions* definitions;
};
typedef char validLayout[sizeof(Scene)==0xa4 && sizeof(Definitions)==0x22ac &&
    sizeof(Bindings)==20 && sizeof(Attachment)==12 && sizeof(Effect)==108 &&
    sizeof(Removal)==44 && sizeof(Offset)==16?1:-1];
}
#endif
