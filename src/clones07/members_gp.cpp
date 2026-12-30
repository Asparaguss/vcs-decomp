#include "../hinges/vehicle_parts.hpp"
#include "../frame_index/parts.hpp"
// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
struct Axes {float x,y,z;};
struct Owner { U matrix[16];void* owned;U state,flags; };
extern "C" {
void applyFirst_08a08ae0(void*);
void applyFirst_08a7fc34(clean_vehicle::Vehicle*);
void applyFirst_08ab4098(void*);
using clean_frame::applyVehicleModel;
void applySecond_088a2e18(void*);
void applySecond_08909b60(void*);
void applySecond_08a59744(void*);
void setupHinges(clean_vehicle::Vehicle*);
void applySecond_08ab36d8(void*);
U passPair_089650f8(U,U);
U passPair_089651e4(U,U);
U passPair_089d23e0(U,U);
U passPair_08a3e9e4(U,U);
U passPair_08a7fa3c(U,U);
U passPair_08b1e578(U,U);

void applyPair_088a2dec(void* self,int arg){
    applyVehicleModel(static_cast<clean_frame::EntityBase*>(self),arg);
    applySecond_088a2e18(self);
}

void applyPair_08909300(void* self){
    applyFirst_08a08ae0(self);
    applySecond_08909b60(self);
}

void applyPair_08a59780(void* self,int arg){
    applyVehicleModel(static_cast<clean_frame::EntityBase*>(self),arg);
    applySecond_08a59744(self);
}

void applyPair_08aacbdc(clean_vehicle::Vehicle* self){
    applyFirst_08a7fc34(self);
    setupHinges(self);
}

void applyPair_08ab379c(void* self){
    applyFirst_08ab4098(self);
    applySecond_08ab36d8(self);
}

U forwardPair_08825dfc(void*,U a,U b){ return passPair_08a7fa3c(a,b); }

U forwardPair_0886bd5c(void*,U a,U b){ return passPair_08a7fa3c(a,b); }

U forwardPair_089655fc(void*,U a,U b){ return passPair_089651e4(a,b); }

U forwardPair_08965d88(void*,U a,U b){ return passPair_089650f8(a,b); }

U forwardPair_089ce460(void*,U a,U b){ return passPair_08a7fa3c(a,b); }

U forwardPair_089d2930(void*,U a,U b){ return passPair_089d23e0(a,b); }

U forwardPair_089f7504(void*,U a,U b){ return passPair_08a7fa3c(a,b); }

U forwardPair_08a3ed60(void*,U a,U b){ return passPair_08a3e9e4(a,b); }

U forwardPair_08aa4be0(void*,U a,U b){ return passPair_08a7fa3c(a,b); }

U forwardPair_08b1beb0(void*,U a,U b){ return passPair_08a7fa3c(a,b); }

U forwardPair_08b1e824(void*,U a,U b){ return passPair_08b1e578(a,b); }
}
