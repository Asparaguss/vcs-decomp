typedef unsigned int U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[1736];
    U f1736;
    U f1740;
    Byte pad1[2228 - 1744];
    int state;
};
extern "C" unsigned gLimit;
extern "C" void fn_08908e78(Obj*, int);
extern "C" void fn_08a08730(Obj*);
extern "C" void fn_08908d60(Obj*, int);
extern "C" void fn_0890be50(Obj*, int);
extern "C" void fn_08909a64(Obj*, void*, int, int, int);
extern "C" void fn_0890c42c(Obj* self, void* p1, U p2)
{
    if (self->state != 0x14) {
        fn_08908e78(self, 0);
        fn_08a08730(self);
    }
    fn_08908d60(self, 0x14);
    fn_0890be50(self, 1);
    self->f1736 = 0;
    fn_08909a64(self, p1, 1, 1, 0);
    self->f1740 = gLimit + p2;
    self->f1736 = gLimit + 3000;
}
