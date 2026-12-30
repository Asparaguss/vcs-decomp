typedef unsigned int U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[456];
    U f456;
    Byte pad1[0x330 - 460];
    Byte f330[16];
};
extern "C" int fn_089f3c20(Byte*);
extern "C" void fn_08909950(Obj* self)
{
    if (fn_089f3c20(self->f330))
        self->f456 &= ~0x80u;
}
