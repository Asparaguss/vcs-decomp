// Reconstruction of function at 0x0890932c.
typedef unsigned int U;
typedef unsigned char Byte;

struct Obj {
    Byte pad000[0x6b4];
    void* field6b4;          // 0x6b4 (1716)
    float field6b8;          // 0x6b8 (1720)
    Byte pad6bc[0x8b4 - 0x6bc];
    int state;               // 0x8b4 (2228)
};

extern "C" int step_08909394(Obj*, void*, int, float);

extern "C" int updatePitch_0890932c(Obj* self)
{
    int s = self->state;
    if (s == 0x11)
        return 0;
    float pitch = 5.0f;
    if (s == 0x16 || s == 0x10)
        pitch = 1.0f;
    return step_08909394(self, (char*)self->field6b4 + 48, 0, pitch);
}
