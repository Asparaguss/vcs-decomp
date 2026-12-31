typedef unsigned int U;
typedef unsigned char Byte;
struct Obj { Byte pad[2276]; int state; };
extern "C" Byte fn_0890c80c(Obj* self)
{
    switch (self->state) {
    case 1: return 1;
    case 2: return 0;
    case 0: break;
    }
    return 1;
}
