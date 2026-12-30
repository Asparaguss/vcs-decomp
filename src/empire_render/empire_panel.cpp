#include "render.hpp"
using namespace clean_empire;
extern "C" void drawHudPanel(Hud* h,Panel* p){
    if(!p->active)return;
    Rect box;
    makeRect(&box,p->x,p->y,p->x+p->w,p->y+p->h);
    writeWord_08b0c498(1);
    resetFont();
    setFontEffectA(1,&p->second);
    setFontEffectB(1,&p->first);
    setFontBox(&box);
    printHudLabel(hudSpace,0,0);
    for(Item* item=p->items.first;item!=p->items.end;++item){
        writeWord_08b0c498(item->style);
        setFontScale(item->scale);
        setFontTint(&item->first);
        setJustification(item->align);
        setHudClip(int(p->x*h->sx),int(p->y*h->sy),int(p->w*h->sx),int(p->h*h->sy));
        drawHudBackdrop(h,p,item);
        drawHudContent(h,p,item);
        setHudClip(0,0,displayWidth,displayHeight);
    }
}
