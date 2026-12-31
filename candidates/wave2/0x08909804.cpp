typedef unsigned int U;
typedef unsigned char Byte;

struct Obj {
    Byte pad0[456];
    U f456;                  // 0x1c8
    Byte pad1[0x6b4 - 0x1cc];
    void* f1716;             // 0x6b4
    Byte pad2[0x6c8 - 0x6b8];
    U f1736;                 // 0x6c8
};

extern "C" void removeReference(void*, void**);
extern "C" void addReference(void*, void**);
extern "C" void fn_0891034c(Obj*, void*);

extern "C" void fn_08909804(Obj* self, void* ref)
{
    self->f456 = (self->f456 | 0x100u) & ~0x200u;
    if (self->f1716)
        removeReference(self->f1716, &self->f1716);
    self->f1716 = ref;
    addReference(ref, &self->f1716);
    fn_0891034c(self, ref);
    self->f1736 = 0;
}
