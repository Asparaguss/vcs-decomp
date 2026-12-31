struct S {
    char pad0[32];
    unsigned f20;
    unsigned f24;
    char pad2[5];
    unsigned char f2d;
};
extern unsigned G_88aa458;
extern "C" void f_88aa458(S* self) {
    if (G_88aa458 - self->f20 >= self->f24) self->f2d = 0;
}
