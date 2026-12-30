#pragma once
#include "../vehicle_model/vehicle_model.hpp"
namespace clean_vehicle {
struct Palette {Byte prefix[0x180]; RGB colors[240];};
struct PaletteService {U prefix[2];Palette* data;};
struct PaintView {Byte prefix[0x56];short model;Byte body[0x224-0x58];Tint first,second;};
extern "C" {
extern int modelCount;
extern Model** models;
extern void* service_08bb3430;
void createPaletteService();
Tint* radarTint(Tint*,int,int,int,int);
Tint primaryPaint(VehicleModel*,Byte);
Tint secondaryPaint(VehicleModel*,Byte);
Tint alternatePaint(VehicleModel*,Byte);
Tint alternateSecondPaint(VehicleModel*,Byte);
extern Byte forceDarkPaint,forceClearPaint;
U randomWord();
}
static inline PaletteService* paletteService(){
    if(!service_08bb3430)createPaletteService();
    return static_cast<PaletteService*>(service_08bb3430);
}
static inline void copyTint(Tint& dst,const Tint& src){dst.r=src.r;dst.g=src.g;dst.b=src.b;dst.a=src.a;}
static inline Byte equalTint(const Tint& a,const Tint& b){
    return a.r==b.r && a.g==b.g && a.b==b.b && a.a==b.a;
}
}
