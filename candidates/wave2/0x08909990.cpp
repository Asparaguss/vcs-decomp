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
extern "C" void fn_08909990(Obj* self, Byte p1, Byte p2, Byte p3, float v)
{
    if ((self->state == 0x11 && p3 == 0) || (self->f456 & 0x40)) return;
    if (self->f1736 < gLimit || p2) {
        self->f456 |= 0x10u;
        self->f456 &= ~0x80u;
        self->f1720 = v;
        self->f1716 = 0;
        self->f1736 = 0;
        self->f456 = (self->f456 & ~0x20u) | ((U)(p1 & 1) << 5);
        if (leaf_089098ec(self)) self->f860 &= ~2u;
    }
}
