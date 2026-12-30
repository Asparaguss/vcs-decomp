#include "../camera_core/view.hpp"
namespace clean_view {
extern "C" {
float angleFromSlope(float,float);

void alignPedView(Camera* camera)
{
    View* v=view(camera);
    v->alignPed=1;
    Entity* ped=playerState();
    if(ped){
        const float x=ped->forward.x;
        const float a=angleFromSlope(ped->forward.y,x);
        v->heading=a<0.f ? a+6.283185307179586f : a;
    }
}

void alignCarView(Camera* camera)
{
    View* v=view(camera);
    v->alignCar=1;
    Entity* ped=playerState();
    if(ped){
        const float x=ped->forward.x;
        const float a=angleFromSlope(ped->forward.y,x);
        v->heading=a<0.f ? a+6.283185307179586f : a;
    }
}
}
}
