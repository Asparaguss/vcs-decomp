struct S_88ab3b0 {
    char pad0[80];
    unsigned* f80;
    char pad1[4];
    int f88;
    char pad2[4];
    int f96;
    char pad3[24];
    short f124;
    char pad4[4];
    char f130;
};
extern "C" void call_15797c(unsigned*);
extern "C" void call_16f0ac(unsigned);
extern "C" void f_88ab3b0(S_88ab3b0* self) {
    self->f88 = 0;
    self->f96 = 0;
    self->f130 &= ~1;
    self->f130 &= ~2;
    self->f124 = 0x101;
    unsigned* p = self->f80;
    unsigned a = p[1];
    call_15797c(p);
    call_16f0ac(a);
    self->f80 = 0;
}
