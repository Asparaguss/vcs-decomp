struct InitState {
    int f0;
    unsigned char f4;
    unsigned char f5;
    unsigned char f6;
    unsigned char f7;
    unsigned char f8;
    unsigned char pad[3];
    int f12;
};
extern "C" InitState* initState(InitState* self) {
    self->f0 = 0;
    self->f4 = 0x60;
    self->f5 = 0x70;
    self->f6 = 0x7f;
    self->f7 = 0x7f;
    self->f8 = 0x7f;
    self->f12 = 0;
    return self;
}
