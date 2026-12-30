#include "../session_clock/model_ids.hpp"
#ifndef CLEAN_FERRIS_HPP
#define CLEAN_FERRIS_HPP
namespace clean_ferris {
typedef unsigned char Byte;
struct Wheel {
    Byte opaque[86];
    short model;
    unsigned other;
    virtual void method1();
    virtual void method2();
    virtual ~Wheel();
};
struct Cabin : Wheel { Byte data[0x1f0-0x60]; };
using clean_session::ModelIds;
struct Pool {
    Byte *data,*status;
    int count,first;
    Wheel* at(int i)const{
        if(i<0||i>=count)return 0;
        if(status[i]&128)return 0;
        return reinterpret_cast<Wheel*>(data)+i;
    }
};
typedef char Layout[sizeof(Wheel)==0x60 && sizeof(Cabin)==0x1f0 ? 1 : -1];
extern "C" {
extern Pool* objectPool;
extern ModelIds* ferrisModels;
extern Wheel* ferrisWheel;
extern Cabin* ferrisCabins[12];
extern float cabinAngle[12],cabinVelocity[12];
extern Byte ferrisState,ferrisFlag;
void resetFerrisFlags();
void markFerrisFlag();
int isFerrisStateThree();
Cabin* ferrisCabin(int);
extern Byte cabinsActive,cabinRequested,deletingCabin;
void releaseStreamId(int);
void removeObject(Cabin*,int);
}
}
#endif
