typedef unsigned int U;
typedef unsigned char Byte;
typedef short S16;
struct Obj {
    Byte pad0[86];
    S16 s86;
    Byte pad1[311 - 88];
    Byte b311;
    Byte pad2[1360 - 312];
    U f1360;
};
extern "C" int fn_0890fd50(Obj*);
extern "C" int fn_0890d44c(Obj*);
extern "C" int fn_0890d46c(Obj*);
extern "C" Byte fn_0890c4d0(Obj* self, Obj* other)
{
    if (fn_0890fd50(self)) return 0;
    if (self->b311 == 1) return 0;
    if (self == other) return 0;
    if (other->s86 == 0x42 || other->s86 == 0x43 ||
        other->s86 == 0x44 || other->s86 == 0x36) return 0;
    U a = self->f1360;
    U b = other->f1360;
    if (a == b) return 1;
    if (a == 0x12) return 0;
    if (b == 6) return 0;
    if (fn_0890d44c(other)) return 0;
    if ((fn_0890d46c(self) || fn_0890d46c(other)) && self->f1360 != other->f1360) return 0;
    return 1;
}
