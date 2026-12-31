typedef unsigned int U;
typedef unsigned char Byte;
typedef short S16;
struct Obj {
    Byte pad0[8];
    U f8;
    Byte pad1[36 - 12];
    float f36;
    Byte pad2[48 - 40];
    S16 s48;
    Byte pad3[456 - 50];
    U f456;
    Byte pad4[464 - 460];
    U f464;
    Byte pad5[1732 - 468];
    int f1732;
};
extern "C" void fn_08909b60(Obj*);
extern "C" void fn_08a08ae0(Obj*);
extern "C" void fn_0890d004(Obj* obj, Obj* self)
{
    Obj* s = self;
    if (obj && obj->s48 == 0x93) {
        s->f464 &= ~0x1000u;
        s->f456 &= ~0x200000u;
        fn_08909b60(s);
        s->f1732 = 0;
        obj->f36 = -1000.0f;
        obj->f8 &= ~8u;
        obj->f8 |= 4u;
        fn_08a08ae0(s);
    }
}
