typedef unsigned int U;
typedef unsigned char Byte;

struct Entry {
    Byte pad0[4];
    void* ptr;
    Byte pad1[20];
};

struct Obj {
    Byte pad0[456];
    U f456;
    U f460;
    Byte pad1[0x35c - 0x1d0];
    U f860;
    Byte pad2[1396 - 0x360];
    Entry entries[8];
    Byte pad3[1716 - (1396 + 28 * 8)];
    void* f1716;
    float f1720;
    Byte pad4[1736 - 1724];
    U f1736;
    Byte pad5[1929 - 1740];
    signed char index789;
    Byte pad6[3228 - 1930];
    float f3228;
};

#define HAS_FLAG(v) ((Byte)(((v) & 0x80) != 0))

extern "C" void fn_0891034c(Obj*, void*);
extern "C" void* itemRecord(void*);

extern "C" void fn_08909744(Obj* self, float v)
{
    self->f456 |= 0x100u;
    self->f456 &= ~0x200u;
    self->f1720 = v;
    self->f1736 = 0;
    self->f1716 = 0;
    fn_0891034c(self, 0);
    if (self->f460 & 0x2000)
        self->f860 &= ~4u;
    int idx = self->index789;
    Entry* e = &self->entries[idx];
    void* item = itemRecord(e->ptr);
    if (HAS_FLAG(reinterpret_cast<U*>(item)[0])) {
        self->f860 |= 4u;
        goto done;
    } else {
        self->f860 &= ~4u;
        goto done;
    }
done: ;
}
