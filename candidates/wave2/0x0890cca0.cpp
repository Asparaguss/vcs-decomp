typedef unsigned int U;
typedef unsigned char Byte;
struct Obj { Byte pad0[456]; U f456; };
extern "C" void fn_0890cca0(void* unused, Obj* self)
{
    U v = self->f456;
    if (v & 0x20000000u)
        self->f456 = v & 0xdfffffffu;
}
