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
void releaseOwned_089d89e0(void*);
extern const U vtable_08ba5810[];
extern const U vtable_08ba7ed0[];
extern const U vtable_08ba949c[];

struct Record_08b6a358 { Byte prefix[36]; const U* methods; };
void destroyDescriptor_08b6a358(Record_08b6a358* self,U flags){
    if(self){
        self->methods=vtable_08ba949c;
        if(self){
            self->methods=vtable_08ba7ed0;
            if(self)self->methods=vtable_08ba5810;
        }
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void releaseOwnedMatrix_0883072c(Owner* self,U flags){
    if(self){
        if((self->flags&1) && self->owned)releaseOwned_089d89e0(self->owned);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
