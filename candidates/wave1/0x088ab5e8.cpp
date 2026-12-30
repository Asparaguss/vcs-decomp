struct S_88ab5e8 {
    char pad[64];
    unsigned f64;
    unsigned gap;
    unsigned f72;
};
extern "C" S_88ab5e8* f_88ab5e8(S_88ab5e8* self) {
    self->f64 = 0;
    self->f72 &= ~1u;
    return self;
}
