#include "../radar/sprite.hpp"
namespace clean_radar_icons { extern "C" Sprite* radarIconTable[]; }
namespace clean_direction {
typedef unsigned char Byte;
using clean_radar_icons::Sprite;
using clean_radar_icons::radarIconTable;
using clean_radar::Tint;
typedef clean_radar::Box Rect;
struct Legend {unsigned short icon;Byte extra[6];};
struct Frame {
    Byte prefix[8];
    Legend entries[75];
    Byte pad[4];
    unsigned short count;
    Byte extra[0x1ac0-0x266];
    Byte alpha;
};
extern "C" {
    float wrapAngle(float);
    extern unsigned radarTime;
    Rect* initRect(Rect*,float,float,float,float);
    Tint* radarTint(Tint*,int,int,int,int);
    void drawIcon(Sprite*,const Rect*,Tint*);
}

// 0881651c. Draw the shadow and icon during the visible phase. The legend
// is updated every time, including the hidden phase. The caller supplies
// space for the next entry. The partial frame view does not check capacity.

extern "C" void drawDirection(Frame* r,float x,float y,float heading) {
    float size=16.f;
    float vertical=size;
    heading=wrapAngle(heading-1.17809725f);
    if(heading<0.f)heading+=6.28318531f;
    Byte direction=Byte(int(7.f-heading/.785398163f));
    if(heading>5.89048624f)direction=7;
    switch(direction) {
    case 0:y+=size-2.f;break;
    case 1:x-=size*.68f-2.f;y+=vertical*.68f-2.f;break;
    case 2:x-=size-2.f;break;
    case 3:x-=size*.68f-2.f;y-=vertical*.68f-2.f;break;
    case 4:y-=size-2.f;break;
    case 5:x+=size*.68f-2.f;y-=vertical*.68f-2.f;break;
    case 6:x+=size-2.f;break;
    case 7:x+=size*.68f-2.f;y+=vertical*.68f-2.f;break;
    }
    if(radarTime%700<=350) {
        Rect rect;
        Tint tint;
        Sprite* sprite=radarIconTable[direction+21];
        drawIcon(sprite,initRect(&rect,x-size+1.f,y-size+1.f,size+x+1.f,size+y+1.f),
                 radarTint(&tint,0,0,0,r->alpha));
        sprite=radarIconTable[direction+21];
        drawIcon(sprite,initRect(&rect,x-size,y-size,size+x,size+y),
                 radarTint(&tint,255,255,255,r->alpha));
    }
    r->entries[r->count].icon=direction+21;
    ++r->count;
}
}
