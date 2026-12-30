#include "view.hpp"
namespace clean_view {
extern "C" {
U slotScript(Camera* camera)
{
    if(view(camera)->slots[view(camera)->active].mode==17)
        return view(camera)->slots[view(camera)->active].script;
    if(view(camera)->slots[(view(camera)->active+1)%2].mode==17)
        return view(camera)->slots[(view(camera)->active+1)%2].script;
    return 0;
}

int activeLook(Camera* camera)
{
    int result=3;
    if(view(camera)->slots[view(camera)->active].mode==18 || view(camera)->slots[view(camera)->active].mode==16 || view(camera)->slots[view(camera)->active].mode==22 || view(camera)->slots[view(camera)->active].mode==4){
        if(view(camera)->slots[view(camera)->active].look!=result)return view(camera)->slots[view(camera)->active].look;
    }
    return result;
}

bool isNeutralLook(Camera* camera)
{
    if(view(camera)->slots[view(camera)->active].mode==16 && view(camera)->slots[view(camera)->active].look==3)return true;
    return false;
}

bool isSideLook(Camera* camera)
{
    if(view(camera)->slots[view(camera)->active].mode==16 && view(camera)->slots[view(camera)->active].look!=3)return true;
    return false;
}

int fadeState(Camera* camera)
{
    if(view(camera)->alpha==0.f)return 0;
    if(view(camera)->alpha==255.f)return 2;
    return 1;
}

void positionActionView(Camera* camera,const Point* from,const Point* up)
{
    View* v=view(camera);
    static_cast<volatile Point*>(&v->from)->q=from->q;
    static_cast<volatile Point*>(&v->up)->q=up->q;
    v->resetUp=0;
}

void setZoom(Camera* camera,float zoom)
{
    View* v=view(camera);
    v->zoom=zoom;
    v->hasZoom=1;
}

void startScriptView(Camera* camera,int transition)
{
    View* v=view(camera);
    v->mode=17;
    v->follow=0;
    v->fixed=0;
    v->lock=0;
    v->transition=transition;
    v->updated=1;
}

void setScriptPercent(Camera* camera,float percent)
{
    if(view(camera)->slots[view(camera)->active].mode==17){
        float phase=percent/100.f;
        view(camera)->slots[view(camera)->active].cursor=phase*view(camera)->slots[view(camera)->active].script;
    }
    else if(view(camera)->slots[(view(camera)->active+1)%2].mode==17)
        view(camera)->slots[(view(camera)->active+1)%2].cursor=percent/100.f*view(camera)->slots[(view(camera)->active+1)%2].script;
}

void finishScript(Camera* camera)
{
    setScriptPercent(camera,100.f);
    view(camera)->angle=1.f;
    view(camera)->lock=1;
}

bool specialRequest(Camera* camera)
{
    int m=view(camera)->request;
    if(m==7||m==34||m==8||m==45||m==47||m==46)return true;
    return false;
}

void endSmoothing(Camera* camera)
{
    if(!view(camera)->recenter)view(camera)->smoothing=0.f;
    else{
        view(camera)->recenter=0;
        view(camera)->smoothingFlag=0;
        view(camera)->smoothing=0.f;
    }
}
}
}
