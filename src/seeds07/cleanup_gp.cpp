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
void deleteObject_08abe2c0(void*);
extern const U vtable_08ba53a8[];
extern const U vtable_08ba9424[];

void deleteIfOwned_0897f8f8(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void destroyPair_088876bc(const U** self,U flags){
    if(self){
        self[0]=vtable_08ba53a8;
        if(self)self[0]=vtable_08ba9424;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
