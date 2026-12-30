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
extern const U vtable_08ba53e0[];
extern const U vtable_08ba5870[];
extern const U vtable_08ba89d0[];
extern const U vtable_08ba9424[];

void deleteIfOwned_089cfafc(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void deleteIfOwned_08a178fc(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void deleteIfOwned_08aa7380(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void deleteIfOwned_08afda88(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void deleteIfOwned_08afef48(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void deleteIfOwned_08b20c24(void* self,U flags){
    if(self && (flags&1))deleteObject_08abe2c0(self);
}

void destroyPair_08887a90(const U** self,U flags){
    if(self){
        self[0]=vtable_08ba53e0;
        if(self)self[0]=vtable_08ba9424;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyPair_088dc198(const U** self,U flags){
    if(self){
        self[2]=vtable_08ba5870;
        if(self)self[2]=vtable_08ba89d0;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}

void destroyPair_088f8200(const U** self,U flags){
    if(self){
        self[2]=vtable_08ba5870;
        if(self)self[2]=vtable_08ba89d0;
        if(flags&1)deleteObject_08abe2c0(self);
    }
}
}
