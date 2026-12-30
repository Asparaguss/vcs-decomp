#include "menu.hpp"
#include "../controller/pad.hpp"
namespace clean_rows {
using namespace clean_cycle_action;
extern "C" void scrollRows(Menu* self)
{
    bool up=false,down=false,left=false,right=false;
    float step=self->step;
    if(float(menuY(controllerForPlayer(0)))>5.0f){
        down=true;
        step=(float(menuY(controllerForPlayer(0)))-5.0f)/123.0f*3.5f*step;
    }else if(float(menuY(controllerForPlayer(0)))<-5.0f){
        up=true;
        step=(float(menuY(controllerForPlayer(0)))+5.0f)/123.0f*3.5f*step;
    }else if(float(menuX(controllerForPlayer(0)))>5.0f){
        left=true;
        step=(float(menuX(controllerForPlayer(0)))-5.0f)/123.0f*3.5f*step;
    }else if(float(menuX(controllerForPlayer(0)))<-5.0f){
        right=true;
        step=(float(menuX(controllerForPlayer(0)))+5.0f)/123.0f*3.5f*step;
    }else if(controllerForPlayer(0)->downHeld()){
        down=true;
    }else if(controllerForPlayer(0)->upHeld()){
        up=true;
    }else if(controllerForPlayer(0)->leftHeld()){
        left=true;
    }else if(controllerForPlayer(0)->rightHeld()){
        right=true;
    }
    switch(self->direction){
    case 0:case 1:
        if(left || right)self->offset-=step;
        break;
    case 2:case 3:case 4:
        if(up || down)self->offset-=step;
        break;
    }
}
}
