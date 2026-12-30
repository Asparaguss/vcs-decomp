#include "../camera_core/view.hpp"
namespace clean_view {
extern "C" {
float cameraGround(Camera*,int);
float activeElevation(Camera* camera)
{
    float ground=cameraGround(camera,0);
    return view(camera)->slots[view(camera)->active].position.v.z-ground;
}

void setHeight(Camera* camera,short height)
{
    if(height==0)view(camera)->height=0.f;
    else if(height==1)view(camera)->height=2.5f;
    else if(height==2)view(camera)->height=3.5f;
    else goto activate; // Unknown presets keep the previous height and still activate the override.
activate:
    view(camera)->primary=1;
}
}
}
