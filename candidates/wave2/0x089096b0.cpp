typedef unsigned int U;
typedef unsigned char Byte;

struct Obj {
    Byte pad0[456];
    U f456;                  // 0x1c8
    U f460;                  // 0x1cc
    Byte pad1[0x35c - 0x1d0];
    U f860;                  // 0x35c
    Byte pad2[0xc9c - 0x360];
    float f3228;             // 0xc9c
};

extern "C" int fn_089f3e6c(Byte*);
extern "C" int keepPed(Obj*);

extern "C" void fn_089096b0(Obj* self)
{
    if (self->f456 & 0x10) {
        self->f860 &= ~2u;
        self->f456 &= ~0x200u;
        return;
    }
    if (fn_089f3e6c(reinterpret_cast<Byte*>(self) + 816)) {
        self->f456 &= ~0x200u;
        return;
    }
    if (keepPed(self))
        self->f3228 = 0.0f;
}
