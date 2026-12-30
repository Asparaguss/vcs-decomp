typedef unsigned int U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[456];
    U f456;
    Byte pad1[860 - 460];
    U f860;
    Byte pad2[1716 - 864];
    void* f1716;
    float f1720;
    Byte pad3[1736 - 1724];
    U f1736;
    Byte pad4[2228 - 1740];
    int state;
};
extern "C" unsigned gLimit;
extern "C" int leaf_089098ec(Obj*);
extern "C" void registerReference(void*, void**);
extern "C" void fn_08909a64(Obj* self, void* p1, Byte p2, Byte p3, Byte p4)
{
    if ((self->state == 0x11 && p4 == 0) || (self->f456 & 0x40)) return;
    if (self->f1736 < gLimit || p3) {
        self->f456 |= 0x10u;
        self->f456 &= ~0x80u;
        self->f1716 = p1;
        registerReference(p1, &self->f1716);
        self->f1720 = 999999.0f;
        self->f1736 = 0;
        self->f456 = (self->f456 & ~0x20u) | ((U)(p2 & 1) << 5);
        if (leaf_089098ec(self)) self->f860 &= ~2u;
    }
}
