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
void deleteObject_0884c71c(void*);
void deleteObject_08ab0094(void*);
void deleteObject_08abe2c0(void*);
void dispose_0884c73c(void*);
void dispose_08a9b6a8(void*);
void finishBase_08aacb80(void*,U);
void finishBase_08ab001c(void*,U);
extern void* service_08bb342c;
extern const U vtable_08ba4838[];
extern const U vtable_08ba8f9c[];
extern const U vtable_08ba8fac[];
extern const U vtable_08ba907c[];

struct Record_08804ce0 { Byte base[92]; const U* methods; };
void destroyDerived_08804ce0(Record_08804ce0* self,U flags){
    if(self){
        self->methods=vtable_08ba4838;
        finishBase_08ab001c(self,0);
        if(flags&1)deleteObject_08ab0094(self);
    }
}

struct Record_0881b048 { Byte base[108]; const U* methods; };
void destroyMember_0881b048(Record_0881b048* self,U flags){
    if(self){
        self->methods=vtable_08ba907c;
        dispose_08a9b6a8(self);
        finishBase_08aacb80(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyObject_0884c6b4(void* self,U flags){
    if(self){
        dispose_0884c73c(self);
        if(flags&1)deleteObject_0884c71c(self);
    }
}

struct Record_088040b8 { U data; const U* methods; };
void destroyService_088040b8(Record_088040b8* self,U flags){
    if(self){
        self->methods=vtable_08ba8fac;
        service_08bb342c=0;
        if(self)self->methods=vtable_08ba8f9c;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
