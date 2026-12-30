typedef unsigned int U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[36];
    float f36;
    Byte pad1[456 - 40];
    U f456;
    Byte pad2[2228 - 460];
    int state;
};
extern "C" void fn_08a08ae0(Obj*);
extern "C" void fn_0890ca8c(Obj* other, Obj* self)
{
    if (other)
        other->f36 = -1000.0f;
    self->f456 &= ~0x2000u;
    if ((Byte)(self->state == 0x2b || self->state == 0x2c)) fn_08a08ae0(self);
}
