typedef unsigned char Byte;
struct Obj { Byte pad0[1360]; int f1360; };
extern "C" int fn_0890d44c(Obj* self)
{
    if (self->f1360 == 0)
        return 1;
    return 0;
}
