typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned U;
extern "C" {
extern const U vtable_08ba513c[];
struct Obj {
    Byte b0; Byte pad[3]; const U* vt;
    Byte rest[0x64-8]; Half h64; Byte b66; Byte tail[0x70-0x67];
};
void* initializeBase_08823698(Obj* self){
    self->b0=0;
    self->vt=vtable_08ba513c;
    self->h64=0;
    self->b66=0;
    return self;
}
}
