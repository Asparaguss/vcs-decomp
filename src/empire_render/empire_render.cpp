#include "render.hpp"
using namespace clean_empire;
extern "C" void delayEmpireRelease(Hud* h){h->skip=5;}
extern "C" void paintHudFrame(Hud*,Rect* r,int pad,Tint* c){
    Rect b;
    Tint tint;
    drawBox(initRect(&b,r->x0-pad,r->y1+pad,r->x1+pad,r->y0-pad),
        radarTint(&tint,c->r,c->g,c->b,c->a),1);
}
extern "C" void drawHudBackdrop(Hud* h,Panel* p,Item* item){
    Rect box;
    makeRect(&box,p->x,p->y,p->x+p->w,p->y+p->h);
    Rect area;
    emptyRect(&area);
    area.x0=0;
    area.x1=0;
    area.y0=p->y+item->y;
    area.y1=area.y0+fontHeight();
    const Half* name=resolveLabel(labels(),item->text.data);
    switch(item->mode){
    case 0:break;
    case 1:
        area.x0=item->x+p->x;
        if(!item->count)area.x1=area.x0+labelLength(name,0,0,&box,1);
        else{
            Half buf[256];
            expandHudValues(h,name,buf,item);
            area.x1=area.x0+labelLength(buf,0,0,&box,1);
        }
        break;
    case 2:
        area.x0=p->x;
        area.x1=area.x0+p->w;
        break;
    }
    if(area.x1!=0.0f)paintHudFrame(h,&area,2,&item->second);
}
extern "C" void drawHudContent(Hud* h,Panel* p,Item* item){
    if(item->kind)drawEmpireSprite(h,p,item);
    else if(!item->count)printHudLabel(resolveLabel(labels(),item->text.data),item->x+p->x,item->y+p->y);
    else{
        Half buf[256];
        expandHudValues(h,resolveLabel(labels(),item->text.data),buf,item);
        printHudLabel(buf,item->x+p->x,item->y+p->y);
    }
}
extern "C" void expandHudValues(Hud*,const Half* key,Half* out,Item* item){
    int values[6];
    for(int i=0;i<6;++i){
        if(i<item->count){
            values[i]=item->values[i];
            continue;
        }
        values[i]=-1;
    }
    insertNumbers(key,values[0],values[1],values[2],values[3],values[4],values[5],out);
}
extern "C" void drawEmpireSprite(Hud*,Panel* p,Item* item){
    saveDictionary();
    selectSlot(findTextureSlot(empireName));
    const char* name=item->text.data;
    Tint color;
    Sprite sprite;
    initSprite(&sprite);
    Rect bounds;
    initRect(&bounds,item->x+p->x,item->y+p->y,
        item->x+p->x+item->width,item->y+p->y+item->height);
    loadSprite(&sprite,name);
    drawIcon(&sprite,&bounds,radarTint(&color,item->first.r,item->first.g,item->first.b,item->first.a));
    restoreDictionary();
    destroyObject_08af42d0(&sprite,2);
}
extern "C" void releaseEmpireHud(Hud* h){
    if(h->skip==1){
        h->skip=0;
        detachDictionary(findTextureSlot(empireName));
    }else if(h->skip>1)--h->skip;
}
extern "C" Particle* initHudParticle(Particle* p){
    p->id=0;
    p->value=0;
    p->active=0;
    saveDictionary();
    selectSlot(findTextureSlot(particleSlot));
    restoreDictionary();
    return p;
}
