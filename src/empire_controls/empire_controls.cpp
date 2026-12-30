#include "access.hpp"
using namespace clean_empire;
extern "C" void setPanelPosition(Hud* h,U index,int x,int y){
    Panel* p=panel(h,index);
    p->x=x;
    p->y=y;
}
extern "C" void setPanelSize(Hud* h,U index,int w,int height){
    Panel* p=panel(h,index);
    p->w=w;
    p->h=height;
}
extern "C" void setPanelActive(Hud* h,U index,bool active){panel(h,index)->active=active;}
extern "C" void setItemScale(Hud* h,U id,float scale){findHudItem(h,id).item->scale=scale;}
extern "C" void setItemStyle(Hud* h,U id,U style){findHudItem(h,id).item->style=style;}
extern "C" void setItemParam(Hud* h,U id,U param){findHudItem(h,id).item->align=param;}
extern "C" void setItemPosition(Hud* h,U id,int x,int y){
    Item* p=findHudItem(h,id).item;
    p->x=x;
    p->y=y;
}
extern "C" void setItemBounds(Hud* h,U id,int left,int right){
    Item* p=findHudItem(h,id).item;
    p->width=left;
    p->height=right;
}
