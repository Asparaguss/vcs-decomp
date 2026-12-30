// US VCS. Whole source candidates generated from a typed exemplar.
// Entry suffixes are provisional. Compilation alone does not promote names.
typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct Manager;
struct EventObject { Byte prefix[0x6bc]; U previous; };
struct Pool { Byte* data; Byte* status; int count,first; };
struct Arena;
extern "C" {
void deleteObject_08abe2c0(void*);
void finishBase_08aad844(void*,U);
extern const U vtable_08ba48f0[];

struct Record_0881c738 { Byte base[92]; const U* methods; };
void destroyDerived_0881c738(Record_0881c738* self,U flags){
    if(self){
        self->methods=vtable_08ba48f0;
        finishBase_08aad844(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
