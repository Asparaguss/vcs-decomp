typedef unsigned int U;
typedef unsigned char Byte;

struct Obj {
    Byte pad0[456];
    U f456;                  // 0x1c8
    Byte pad1[0x35c - 0x1cc];
    U f860;                  // 0x35c
    Byte pad2[0x6c8 - 0x360];
    U f1736;                 // 0x6c8
    Byte pad3[0xc9c - 0x6cc];
    float f3228;             // 0xc9c
};

extern "C" int keepPed(Obj*);

extern "C" void fn_08909880(Obj* self)
{
    if (self->f456 & 0x100) {
        self->f456 &= ~0x100u;
        U v = self->f456 | 0x200u;
        U a = self->f860;
        self->f456 = v;
        a &= ~4u;
        self->f860 = a;
        self->f1736 = 0;
    }
    if (keepPed(self))
        self->f3228 = 0.0f;
}
