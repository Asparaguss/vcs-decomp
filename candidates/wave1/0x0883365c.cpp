typedef unsigned char Byte;
typedef unsigned int Word;
struct Inner_883365c { unsigned char pad0[208]; Word flags; };
struct S_883365c {
    unsigned char pad0[352];
    Inner_883365c* inner;
    unsigned char pad1[944-356];
};
extern "C" int sub_309940(void*);
extern "C" void sub_309904(void*, void*, int);
extern "C" void f_883365c(S_883365c* self, void* arg) {
    void* p = (void*)((char*)self + 944);
    if (sub_309940(p) == 3) return;
    Word v = self->inner->flags;
    int x = (v & 0x100) != 0;
    Byte b = x;
    if (b) sub_309904(p, arg, 3);
    else sub_309904(p, arg, 2);
}
