#include "view.hpp"
namespace clean_view {
extern "C" {
void setCameraOffset(Camera* camera,const Point* offset){static_cast<volatile Point*>(&view(camera)->offset)->q=offset->q;}

void adjustFade(Camera* camera,Byte red,Byte green,Byte blue)
{
    if(view(camera)->fading||float(fadeAlpha)==255.f)return;
    view(camera)->special=0;
    if(red==2 && green==2 && blue==2)view(camera)->special=1;
    fadeRed=red;
    fadeGreen=green;
    fadeBlue=blue;
}

void setCameraAim(Camera* camera,const Point* aim){static_cast<volatile Point*>(&view(camera)->aim)->q=aim->q;}
}
}
