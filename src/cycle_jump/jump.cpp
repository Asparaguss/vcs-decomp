#include "../camera_core/view.hpp"
#include "../controller/pad.hpp"

namespace clean_named { struct Ped; extern "C" int keepPed(Ped*); }
namespace clean_images {
struct ModelManager;
extern "C" {
extern ModelManager* modelManager;
void initModelManager();
}
}
namespace clean_cycle_action {
using clean_actions::Animation;
using clean_actions::Actor;
using clean_actions::Byte;
using clean_actions::D_08bb3b5c;
using clean_images::ModelManager;
using clean_images::modelManager;
using clean_images::initModelManager;
using clean_player::playerState;
struct Jump {
    Byte base[0x48];
    unsigned flags;
    Byte toPower[0x25c-0x4c];
    float power;
    Byte opaque[5];
    signed char options;
    Byte toRider[0x384-0x266];
    Actor* rider;
    Byte toMotion[0x4c0-0x388];
    float motion[4];
    Byte toGroup[0x5e4-0x4d0];
    int group;
    Byte toCharge[0x630-0x5e8];
    float charge;
    Byte toActive[0x650-0x634];
    Byte active,pad[0x660-0x651];
};
struct ActorPower { Byte prefix[0x4f8]; float power; };
struct Blend { Byte prefix[0x10]; float weight; };
typedef char validJump[sizeof(Jump)==0x660 ? 1 : -1];
extern "C" {
extern float maxCycleCharge;
Animation* findRiderAnimation(void*,int);
void* blendAnimation(ModelManager*,void*,int,int,float);
Pad* controllerForPlayer(int);
int jumpPressed(Pad*);
int jumpHeld(Pad*);
void seekRiderAnimation(Animation*,float);
void onAnimationEnd(Animation*,void(*)(Animation*,Jump*),Jump*);
void applyCycleJump(Animation*,Jump*);
}
inline ModelManager* manager(){
    if(!modelManager)initModelManager();
    return modelManager;
}
inline void fadeJump(Animation* a){
    a->speed=-8.0f;
    a->flags|=1;
    a->flags|=4;
}
extern "C" {

void advanceCycleJump(Jump* self){
    Animation* clip=0;
    if(self->rider)clip=findRiderAnimation(self->rider->instance,205);
    if(!(self->flags&0x1f0) && self->rider && clean_named::keepPed(reinterpret_cast<clean_named::Ped*>(self->rider))){
        Pad* pad=controllerForPlayer(0);
        if(jumpPressed(pad) && !pad->disabled && self->charge==0.0f){
            self->charge+=D_08bb3b5c;
            clip=static_cast<Animation*>(blendAnimation(manager(),self->rider->instance,self->group,205,8.0f));
            seekRiderAnimation(clip,0.0f);
            clip->flags&=~1;
        }
        if(self->charge>0.0f){
            if(pad->disabled){
                self->charge=0.0f;
                if(clip)fadeJump(clip);
            }else if(!clip)self->charge=0.0f;
            else if(jumpHeld(pad)){
                self->charge+=D_08bb3b5c;
                if(self->charge>maxCycleCharge)self->charge=maxCycleCharge;
                seekRiderAnimation(clip,0.06f);
            }else{
                clip->flags|=1;
                onAnimationEnd(clip,applyCycleJump,self);
            }
        }else if(clip)fadeJump(clip);
        if(clip && reinterpret_cast<Blend*>(clip)->weight>0.5f){
            self->power=0.0f;
            reinterpret_cast<ActorPower*>(playerState())->power=0.0f;
            if(!Byte((self->options&32)!=0) &&
               (self->motion[0]<1.0f || self->motion[1]<1.0f || self->motion[2]<1.0f || self->motion[3]<1.0f))
                self->active=1;
        }
    }else if(clip)fadeJump(clip);
}
}
}
