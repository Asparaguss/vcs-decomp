typedef unsigned int U;
typedef unsigned char Byte;
typedef short S16;
struct Obj {
    Byte pad0[1352];
    U f1352;
    Byte pad1[1924 - 1356];
    S16 s1924;
};
extern "C" unsigned gLimit;
extern "C" char gTable[];
extern "C" void fn_0890905c(Obj*);
extern "C" int fn_0890c074(Obj* self)
{
    if (self->f1352 < gLimit) {
        fn_0890905c(self);
        int idx = self->s1924;
        int* p = (int*)(gTable + (idx << 6));
        *(p + 16) = 0;
        self->s1924 = -1;
        return 1;
    }
    return 0;
}
