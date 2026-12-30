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
void finishBase_08a8223c(void*,U);
void finishBase_08aad844(void*,U);
extern const U vtable_08ba4b78[];
extern const U vtable_08ba6260[];
extern const U vtable_08ba6ad8[];
extern const U vtable_08ba7ac8[];
extern const U vtable_08ba8608[];

struct Record_08826bbc { Byte base[92]; const U* methods; };
void destroyDerived_08826bbc(Record_08826bbc* self,U flags){
    if(self){
        self->methods=vtable_08ba4b78;
        finishBase_08a8223c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_089cec08 { Byte base[92]; const U* methods; };
void destroyDerived_089cec08(Record_089cec08* self,U flags){
    if(self){
        self->methods=vtable_08ba6260;
        finishBase_08aad844(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b1c6f8 { Byte base[92]; const U* methods; };
void destroyDerived_08b1c6f8(Record_08b1c6f8* self,U flags){
    if(self){
        self->methods=vtable_08ba8608;
        finishBase_08aad844(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b6d8d0 { Byte base[92]; const U* methods; };
void destroyDerived_08b6d8d0(Record_08b6d8d0* self,U flags){
    if(self){
        self->methods=vtable_08ba6ad8;
        finishBase_08aad844(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

struct Record_08b706c8 { Byte base[92]; const U* methods; };
void destroyDerived_08b706c8(Record_08b706c8* self,U flags){
    if(self){
        self->methods=vtable_08ba7ac8;
        finishBase_08a8223c(self,0);
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
