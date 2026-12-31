typedef unsigned int U;
typedef short S16;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[0x388];
    S16 s388;
    S16 s38a;
    U arr[8];
};
extern "C" void fn_0890b488(Obj* self)
{
    for (int i = 0; i < 8; ++i)
        self->arr[i] = 0;
    self->s388 = 0;
    self->s38a = 0;
}
