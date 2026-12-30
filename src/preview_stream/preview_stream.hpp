#ifndef VCS_ACTOR_PREVIEW_HPP
#define VCS_ACTOR_PREVIEW_HPP
#include "../pressure/entity.hpp"
namespace clean_preview {
using clean_pressure::Entity;
using clean_pressure::Model;
using clean_pressure::U;
using clean_pressure::Byte;
typedef unsigned long long Wide;
struct Actor:Entity {Byte reservedActor[0x308-0x60];int stance;};
struct Choice {
    const char* name;
    const char* label;
    int group,slot,alternate;
};
struct Preview {
    Actor* actor;
    float angle;
    Byte waiting;
    int model,next,pending,selected;
    float since,other;
    void* owner;
};
typedef char validLayout[sizeof(Entity)==0x60 && sizeof(Actor)==0x30c &&
                      sizeof(Choice)==20 && sizeof(Preview)==40 ? 1 : -1];
extern "C" {
extern Choice previewChoices[82];
extern int previewSelection;
extern float D_08bb3b60;
extern Model** models;
extern int modelCount;
void freeObject(Byte*);
Wide sceKernelGetSystemTimeWide();
int sceKernelSysClock2USecWide(Wide,U*,U*);
void cancelIdleReads();
Model* findModelByName(const char*,int*);
bool streamReady(int);
U streamFlags(int);
Byte archiveContains(int);
void requestById(int,U,const char*);
void requestNamedModel(int,const char*,U);
void removeArchiveEntry(int);
int evictPed();
void pollStreaming();
void selectPreview(Preview*,int);
void clearPreview(Preview*);
}
inline Model* model(int i){return i<modelCount?models[i]:0;}
static inline float seconds(){
    U sec,micro;
    sceKernelSysClock2USecWide(sceKernelGetSystemTimeWide(),&sec,&micro);
    return int(micro)*0.000001f+int(sec);
}
}
#endif
