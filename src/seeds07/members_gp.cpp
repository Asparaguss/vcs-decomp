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
using clean_frame::applyVehicleModel;
void applySecond_088336f4(void*);
U passPair_08a7fa3c(U,U);

void applyPair_08833730(void* self,int arg){
    applyVehicleModel(static_cast<clean_frame::EntityBase*>(self),arg);
    applySecond_088336f4(self);
}

U forwardPair_0881b210(void*,U a,U b){ return passPair_08a7fa3c(a,b); }
}
