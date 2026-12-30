typedef unsigned char Byte;
struct Obj { Byte pad0[1360]; int f1360; };
extern "C" int fn_0890d46c(Obj* self)
{
    int v = self->f1360;
    if (v >= 7 && v < 16)
        return 1;
    return 0;
}
