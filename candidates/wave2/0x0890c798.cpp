typedef unsigned int U;
typedef unsigned char Byte;
struct Obj { Byte pad[2276]; int state; };
extern "C" int fn_08910b38(Obj*);
extern "C" Byte fn_0890c798(Obj* self)
{
    if (fn_08910b38(self)) return 0;
    switch (self->state) {
    case 1: return 1;
    case 2: return 0;
    case 0: break;
    }
    return 1;
}
