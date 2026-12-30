#include "view.hpp"
namespace clean_view {
extern "C" {
void setFixedView(Camera* camera,const Point* focus,short transition,int owner)
{
    bool allow=true;
    if((owner==3||owner==2)&&view(camera)->owner==1)allow=false;
    if(allow){
        view(camera)->owner=owner;
        view(camera)->fixed=1;
        view(camera)->mode=15;
        view(camera)->follow=0;
        static_cast<volatile Point*>(&view(camera)->focus)->q=focus->q;
        view(camera)->transition=transition;
        view(camera)->updated=1;
    }
}

bool viewIndex(Camera*,int mode,int* index)
{
    switch(mode){
        case 1:*index=0;return true;
        case 2:*index=1;return true;
        case 3:*index=2;return true;
        case 5:*index=3;return true;
        case 4:*index=4;return true;
        default:return false;
    }
}
}
}
