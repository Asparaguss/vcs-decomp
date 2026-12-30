#include "../empire_controls/access.hpp"
using namespace clean_empire;
extern "C" void drawEmpireHud(Hud* h){
    Panel** end=h->end;
    Panel** first=h->first;
    for(U i=0;i<U(end-first);++i,end=h->end,first=h->first){
        if(i>=U(end-first)){
            badPanel(vectorError);
            first=h->first;
        }
        drawHudPanel(h,first[i]);
    }
}
extern "C" void clearEmpireHud(Hud* h){
    Panel** end=h->end;
    Panel** first=h->first;
    for(U i=0;i<U(end-first);++i,end=h->end,first=h->first){
        if(i>=U(end-first)){
            badPanel(vectorError);
            first=h->first;
        }
        clearItems(&first[i]->items);
        end=h->end;
        first=h->first;
        if(i>=U(end-first)){
            badPanel(vectorError);
            first=h->first;
        }
        first[i]->active=0;
    }
}
extern "C" void setPanelColor(Hud* h,U index,Color c){panel(h,index)->first=c;}
extern "C" void setPanelBorder(Hud* h,U index,Color c){panel(h,index)->second=c;}
extern "C" void setItemColor(Hud* h,U id,Color c){findHudItem(h,id).item->first=c;}
extern "C" void setItemBorder(Hud* h,U id,int mode,Color c){
    Item* p=findHudItem(h,id).item;
    p->mode=mode;
    Color& border=p->second;
    border=c;
}
