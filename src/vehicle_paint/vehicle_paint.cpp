#include "vehicle_paint.hpp"
namespace clean_vehicle {
static inline Tint sharedTint(int index){
    const RGB& rgb=paletteService()->data->colors[index];
    Tint out;
    radarTint(&out,rgb.r,rgb.g,rgb.b,255);
    return out;
}
extern "C" Tint primaryPaint(VehicleModel* m,Byte slot){
    Byte (*pairs)[2]=m->standard;
    int index=pairs[slot][0];
    if(index>=240){
        const RGB* colors=m->custom;
        Tint out;
        radarTint(&out,colors[index-240].r,colors[index-240].g,colors[index-240].b,255);
        return out;
    }
    return sharedTint(index);
}
extern "C" Tint secondaryPaint(VehicleModel* m,Byte slot){
    Byte (*pairs)[2]=m->standard;
    int index=pairs[slot][1];
    if(index>=240){
        const RGB* colors=m->custom;
        Tint out;
        radarTint(&out,colors[index-240].r,colors[index-240].g,colors[index-240].b,255);
        return out;
    }
    return sharedTint(index);
}
extern "C" Tint alternatePaint(VehicleModel* m,Byte slot){
    Byte (*pairs)[2]=m->alternate;
    int index=pairs[slot][0];
    if(index>=240){
        const RGB* colors=m->custom;
        Tint out;
        radarTint(&out,colors[index-240].r,colors[index-240].g,colors[index-240].b,255);
        return out;
    }
    return sharedTint(index);
}
extern "C" Tint alternateSecondPaint(VehicleModel* m,Byte slot){
    Byte (*pairs)[2]=m->alternate;
    int index=pairs[slot][1];
    if(index>=240){
        const RGB* colors=m->custom;
        Tint out;
        radarTint(&out,colors[index-240].r,colors[index-240].g,colors[index-240].b,255);
        return out;
    }
    return sharedTint(index);
}
extern "C" void applyPaint(VehicleModel* m,Tint& a,Tint& b){
    clean_table::Entry** mat=m->primary;
    if(a.r!=m->paintA.r || a.g!=m->paintA.g || a.b!=m->paintA.b){
        while(*mat){
            (*mat)->tint.r=a.r;
            (*mat)->tint.g=a.g;
            (*mat)->tint.b=a.b;
            ++mat;
        }
        copyTint(m->paintA,a);
    }
    if(b.r!=m->paintB.r || b.g!=m->paintB.g || b.b!=m->paintB.b){
        mat=m->secondary;
        while(*mat){
            (*mat)->tint.r=b.r;
            (*mat)->tint.g=b.g;
            (*mat)->tint.b=b.b;
            ++mat;
        }
        copyTint(m->paintB,b);
    }
}
extern "C" int cyclePaint(VehicleModel* m,Tint& a,Tint& b){
    Tint value;
    if(!m->pairs || forceDarkPaint){
        Tint dark;
        copyTint(a,*radarTint(&dark,5,5,5,255));
        copyTint(b,*radarTint(&dark,5,5,5,255));
        return 100;
    }
    if(forceClearPaint){
        Tint clear;
        copyTint(a,*radarTint(&clear,0,0,0,0));
        copyTint(b,*radarTint(&clear,0,0,0,0));
        return 101;
    }
    m->paintIndex=(m->paintIndex+1)%m->pairs;
    value=primaryPaint(m,m->paintIndex);
    copyTint(a,value);
    value=secondaryPaint(m,m->paintIndex);
    copyTint(b,value);
    if(m->pairs>1){
        PaintView* current=reinterpret_cast<PaintView*>(currentVehicle());
        if(current && model(current->model)==m &&
           current->first.r==a.r && current->second.r==b.r &&
           current->first.g==a.g && current->second.g==b.g &&
           current->first.b==a.b && current->second.b==b.b){
            Tint next;
            m->paintIndex=(m->paintIndex+1)%m->pairs;
            next=primaryPaint(m,m->paintIndex);
            copyTint(a,next);
            next=secondaryPaint(m,m->paintIndex);
            copyTint(b,next);
        }
    }
    return m->paintIndex;
}
extern "C" void varyPaint(VehicleModel* m,Tint& a,Tint& b){
    if(forceDarkPaint){
        Tint dark;
        copyTint(a,*radarTint(&dark,5,5,5,255));
        copyTint(b,*radarTint(&dark,5,5,5,255));
        return;
    }
    if(forceClearPaint){
        Tint clear;
        copyTint(a,*radarTint(&clear,0,0,0,0));
        copyTint(b,*radarTint(&clear,0,0,0,0));
        return;
    }
    if(m->pairs>1){
        for(int i=0;i<8 && equalTint(a,m->lastA) && equalTint(b,m->lastB);++i){
            int pairs=m->pairs;
            Byte pick=Byte(((long long)randomWord()*pairs)>>31);
            Tint value;
            value=primaryPaint(m,pick);
            copyTint(a,value);
            value=secondaryPaint(m,pick);
            copyTint(b,value);
        }
    }
    copyTint(m->lastA,a);
    copyTint(m->lastB,b);
}
}
