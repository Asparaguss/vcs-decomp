typedef unsigned int U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[464];
    U f464;
    Byte pad1[1372 - 468];
    int f1372;
    Byte pad2[2240 - 1376];
    U f2240;
};
extern "C" unsigned gLimit;
extern "C" void fn_0890ff64(Obj*);
extern "C" int fn_08960424(U);
extern "C" void fn_0891c44c(Obj*);
extern "C" void fn_08929c28(Obj*);
extern "C" void fn_0890d7c0(Obj*);
extern "C" void fn_08929ee4(Obj*);
extern "C" void fn_0890cccc(int a, Obj* self)
{
Obj* s = self;
    if (!(s->f2240 < gLimit) && !(s->f464 & 0x100000u)) {
        U mask = 0x80000u;
        if (!(s->f464 & mask) && s->f1372 == 0) {
        fn_0890ff64(s);
        s->f464 |= mask;
        s->f1372 = fn_08960424(s->f464);
        fn_0891c44c(s);
        fn_08929c28(s);
        }
    }
    s->f2240 = 0;
    fn_0890d7c0(s);
    fn_08929ee4(s);
}
