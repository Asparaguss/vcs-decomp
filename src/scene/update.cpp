#include "scene_objects.hpp"
#include "../camera_core/view.hpp"
#include "../script/labels.hpp"
#include "../message_lifetime/message_lifetime.hpp"
#include "../transition/transition.hpp"
namespace clean_scene {using clean_transition::Control;}
namespace clean_scene {
using namespace clean_heap;
using clean_labels::Half;
using clean_labels::labels;
using clean_labels::resolveLabel;
using clean_view::view;
using original::Camera;
using vcs::archive::ModelObject;
extern "C" {
extern const char finale[7];
extern float sceneStep,D_08bb3b5c;
extern Camera sceneCamera;
extern Control service_08bb3bb8;
void placeSceneActors(Scene*);
void hideSceneObjects(Scene*);
void pauseStreaming();
void installSceneActors(Scene*);
void resumeStreaming();
int lowerFlag(int);
U startTransition(Control*);
U sceneClock(Scene*);
void postLabel_08ab9068(const Half*,int,int,int,Byte);
void sizeSceneModel(ModelObject*,int);
U slotScript(Camera*);
void fadeScene(Camera*,float,short);
void finishSceneCamera(Scene*);
bool skipSceneInput(Scene*);
}
static inline int sceneDiff(const char* a,const char* b)
{
    while(*a){
        char x,y;
        if(lowerFlag(*a))x=*a-32;else x=*a;
        if(lowerFlag(*b))y=*b-32;else y=*b;
        ++a;
        if(x!=y)return 1;
        ++b;
    }
    if(*b)return 1;
    return 0;
}

extern "C" void updateScene(Scene* self)
{
    if(self->stage==1){
        pauseStreaming();
        installSceneActors(self);
        resumeStreaming();
        return;
    }
    if(self->stage!=2)return;
    Byte ready;
    switch(self->playing){
    case 1:
        placeSceneActors(self);
        hideSceneObjects(self);
        ++self->playing;
        ready=self->unknown12;
        break;
    case 2:case 3:
        ++self->playing;
        ready=self->unknown12;
        break;
    case 4:
        self->playing=0;
        if(sceneDiff(self->name,finale))startTransition(&service_08bb3bb8);
        ready=self->unknown12;
        break;
    default:
        ready=self->unknown12;
        break;
    }
    if(ready){
        self->time+=sceneStep/50.0f;
        U ms=sceneClock(self);
        if(self->field44<self->lines && U(self->definitions->starts[self->field44])<ms){
            const Half* text=resolveLabel(labels(),self->definitions->labels[self->field44]);
            postLabel_08ab9068(text,self->definitions->durations[self->field44],1,0,1);
            ++self->field44;
        }
        for(int i=0;i<self->actorCount;++i){
            Actor* actor=self->definitions->actors[i];
            int id=actor->model;
            if(id>=0x17c && id<0x186) {
                sizeSceneModel(static_cast<ModelObject*>(actor->instance),id);
            }
        }
        if(self->camera){
            if(sceneDiff(self->name,finale) && view(&sceneCamera)->slots[view(&sceneCamera)->active].mode==17 && self->stage==2){
                if(slotScript(&sceneCamera)<ms+1000U && !self->flag9f){
                    self->flag9f=1;
                    fadeScene(&sceneCamera,1.0f,0);
                }
                if(self->skipping){
                    self->skipRemaining-=U(D_08bb3b5c/50.0f*1000.0f);
                    if(self->skipRemaining<0){
                        showBigLabel(display(),0,1);
                        self->flag16=1;
                        finishSceneCamera(self);
                        self->skipping=0;
                        self->skipRemaining=0;
                    }
                }else if(skipSceneInput(self)){
                    self->skipping=1;
                    self->skipRemaining=1000;
                    fadeScene(&sceneCamera,1.0f,0);
                }
            }
        }
    }
}
}
