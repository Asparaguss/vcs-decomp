#include "../actions_core/actions.hpp"
namespace clean_named {struct Ped;extern "C" int keepPed(Ped*);}
namespace clean_actions {
using original::sceneCamera;
using original::Camera;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 {float x,y,z,w;};
union Point {V4 v;Quad q;};
struct FollowMode {Byte prefix[0x800];int mode;};
struct ActorPose {Point basis[3],position;};
static inline int controlled(Actor* actor){return clean_named::keepPed(reinterpret_cast<clean_named::Ped*>(actor));}
static inline const volatile Point* position(Actor* actor){return &reinterpret_cast<ActorPose*>(actor)->position;}
extern "C" {
void cameraImpact(Camera*,float,float,float,float);
void setCameraThree(State*,Actor*,const Point*);
void setCameraFour(State*,Actor*,const Point*);
void setActionMode(State* self,Actor* who,int mode)
{
    if(reinterpret_cast<FollowMode*>(&sceneCamera)->mode)return;
    Point focus;
    if(self->target){
        if(self->target->isActor()&&!controlled(self->target)&&!controlled(who))return;
        focus.q=position(self->target)->q;
        goto apply;
    }else{
        if(!controlled(who))return;
        focus.q=position(who)->q;
        focus.v.y+=.01f;
    }
apply:
    switch(mode){
        case 1:cameraImpact(&sceneCamera,.05f,focus.v.x,focus.v.y,focus.v.z);break;
        case 4:setCameraFour(self,who,&focus);break;
        case 2:cameraImpact(&sceneCamera,.15f,focus.v.x,focus.v.y,focus.v.z);break;
        case 3:setCameraThree(self,who,&focus);break;
        default:break;
    }
}
}
}
