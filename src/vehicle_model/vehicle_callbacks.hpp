#pragma once
#include "vehicle_model.hpp"
namespace clean_vehicle {
using clean_clump::visitModelObjects;
extern "C" {
extern const char highName[4],lowName[4],distantName[5];
const char* getMotionFrameName(void*);
const char* findPartName(const char*,const char*);
void* visitLevelMaterials(void*,Byte* (*)(Byte*,void*),void*);

void setPartRender(Level*,Level* (*)(Level*));
Byte* checkVehicleAlpha(Byte*,void*);
Level* markVehicleDamage(Level*,int);
Level* queueFarPart(Level*);
Level* drawFarPart(Level*);
Level* queueMidPart(Level*);
Level* drawMidPart(Level*);
Level* drawDistantPart(Level*);
Object* setRoadPart(Object*,int);
Object* setRotorPart(Object*,int);
Object* setBoatPart(Object*,int);
Object* setFarPart(Object*,int);
Object* setPlanePart(Object*,int);
}

}
