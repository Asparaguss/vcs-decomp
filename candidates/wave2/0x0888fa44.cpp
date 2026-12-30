extern "C" {
extern void sub_08a696f8();
extern void sub_08a66048(void*);
extern char vtable_0888fa44[16];
struct Obj {
    char pad0[72];
    unsigned flags72;
    char pad1[16];
    const void* vtable;
    char pad2[140];
    unsigned flags236;
    char pad3[112];
    void* link;
};
Obj* init_0888fa44(Obj* p, void* arg)
{
    sub_08a696f8();
    p->vtable = vtable_0888fa44;
    p->link = arg;
    asm volatile("" ::: "memory");
    p->flags72 |= 0xe;
    p->flags236 |= 4;
    p->flags236 |= 8;
    p->flags72 &= ~0x200u;
    p->flags72 |= 0x200u;
    sub_08a66048(p);
    return p;
}
}
