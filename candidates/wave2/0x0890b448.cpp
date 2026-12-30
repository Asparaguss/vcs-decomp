typedef unsigned int U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[456];
    U f456;
    Byte pad1[1368 - 460];
    U f1368;
    Byte pad2[1740 - 1372];
    U f1740;
};
extern "C" void fn_08a08ae0(Obj*);
extern "C" void fn_0890b448(Obj* self)
{
    fn_08a08ae0(self);
    self->f456 &= 0xbfffffffu;
    self->f1740 = 0;
    self->f1368 = 0;
}
