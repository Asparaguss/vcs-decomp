#pragma once
#include "../pressure/entity.hpp"
#include "../clump_list/clump.hpp"
#include "../radar/sprite.hpp"
namespace clean_vehicle {
using clean_pressure::Model;
using clean_clump::Object;
using clean_clump::Clump;
using clean_clump::attachClumpLevel;
using clean_clump::detachClumpLevel;
using clean_atomic::Level;
using clean_atomic::addLevelFlags;
using clean_atomic::releaseLevel;
using clean_atomic::initialize_0895b9c8;
using clean_atomic::U;
struct Axis {float x,y,z;};
struct ClumpModel:Model {
    Object* clump;
    int animationValue;
    virtual void destroyClump();
};
struct RGB {Byte r,g,b;};
}
namespace clean_player {struct Entity; extern "C" Entity* currentVehicle();}
namespace clean_vehicle {
using clean_radar::Tint;
using clean_player::currentVehicle;
// Current view through the paint selector at +0x278.
struct VehicleModel:ClumpModel {
    Tint lastA,lastB;
    Byte pad0[0x54-0x38];
    int kind;
    float scale;
    Byte pad1[0x158-0x5c];
    char label[8];
    Byte reserved160,pairs,reserved162;
    Byte standard[8][2],alternate[2][2];
    RGB custom[4];
    Byte reserved183;
    Tint paintA,paintB;
    clean_table::Entry* primary[30];
    clean_table::Entry* secondary[25];
    Level** levels;
    int vehicleAnimation;
    short wheel;
    Byte pad3[5];
    signed char count;
    Byte paintIndex;
};

struct VehicleImage { Object* clump; int count; Level** levels; clean_table::Entry* primary[30]; clean_table::Entry* secondary[25]; };
struct Part { const char* name; U frame; U flags; };
struct Query { U id; RenderFrame* result; };
typedef char validLayout[sizeof(Model)==40 && sizeof(Level)==52 && sizeof(VehicleModel)==0x27c && sizeof(VehicleImage)==0xe8 ? 1 : -1];
extern "C" {
extern int modelCount;
extern Model** models;
extern Part* vehicleParts[];
void retainField(void*,int,int);
void forgetField(void*,int);
void prepareModel(void*);
void* retainGeometry(void*,int);
void prepareClump(Object*);
void retainClumpGeometry(Object*);
RenderFrame* visitChildren(RenderFrame*,RenderFrame* (*)(RenderFrame*,void*),void*);
RenderFrame* visitLevels(RenderFrame*,Level* (*)(Level*,int),int);
U readWord_089452fc(const U*);
int destroyFrame(RenderFrame*);
Level* drawModelLevel(Level*);
void setPartRender(Level*,Level* (*)(Level*));
RenderFrame* scaleFrame(RenderFrame*,const Axis*,int);
void bindVehicleClump(VehicleModel*,Object*,void*);
RenderFrame* findPartFrame(RenderFrame*,void*);
Level* dropVehiclePart(Level*,int);
extern const char damagedName[5],intactName[4];
const char* getMotionFrameName(void*);
const char* findPartName(const char*,const char*);
Byte* member_08b3e084(Byte*);
}
static inline Model* model(int i){return i<modelCount?models[i]:0;}

}
