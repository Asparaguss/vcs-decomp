#include "../radar/sprite.hpp"
namespace clean_radar_icons {
using clean_radar::Byte;
using clean_radar::Tint;
using clean_radar::Point;
using clean_radar::Box;
struct MapLegendEntry {short icon;Byte extra[2];Tint tint;};
struct MapIcons {
    Byte base[8];
    MapLegendEntry entries[75];
    Byte pad[4];
    unsigned short count;
    Byte toTint[2];
    Tint first,second;
    Byte toRange[0x1ab8-0x270];
    float range;
    Byte toAlpha[4];
    Byte alpha;
    Byte extra[2];
    Byte mapMode;
};
typedef char validMapIcons[sizeof(MapIcons)==0x1ac4 ? 1 : -1];
extern "C" {
extern Sprite* radarIconTable[];
extern unsigned* service_08bb3438;
void createService_08b657e8();
Byte readByte_089baa68(const Byte*);
void refreshRadarOrientation(MapIcons*);
extern float radarOriginX,radarOriginY;
Box* initRect(Box*,float,float,float,float);
Tint* radarTint(Tint*,int,int,int,int);
void drawIcon(Sprite*,const Box*,Tint*);

static inline void copyLegendTint(Tint& dest,const Tint* in)
{
    dest.r=in->r;
    dest.g=in->g;
    dest.b=in->b;
    dest.a=in->a;
}

void prepareMapLegend(MapIcons* map)
{
    refreshRadarOrientation(map);
    if(!service_08bb3438)createService_08b657e8();
    map->alpha=readByte_089baa68(reinterpret_cast<const Byte*>(service_08bb3438));
    radarOriginX=0.f;
    radarOriginY=0.f;
    map->range=1000.f;
    for(unsigned short i=0;i<75;i++){
        map->entries[i].icon=0;
        Tint tint;
        copyLegendTint(map->entries[i].tint,radarTint(&tint,0,0,0,map->alpha));
    }
    map->count=1;
    Tint active;
    copyLegendTint(map->first,radarTint(&active,0,0,0,map->alpha));
    copyLegendTint(map->second,radarTint(&active,0,0,0,map->alpha));
}

// Map mode scans the entire legend. The caller must provide space for a new entry.
void drawMapIcon(MapIcons* map,unsigned short icon,float x,float y,Byte alpha,Byte red,Byte green,Byte blue)
{
    Box box;
    Tint tint;
    drawIcon(radarIconTable[icon],initRect(&box,x-6.f,y-6.f,x+6.f,y+6.f),
             radarTint(&tint,red,green,blue,alpha));
    if(map->mapMode){
        bool found=false;
        for(unsigned short i=0;i<75;i++){
            if(icon==map->entries[i].icon)found=true;
        }
        if(!found){
            map->entries[map->count].icon=icon;
            ++map->count;
        }
    }
}
}
}
