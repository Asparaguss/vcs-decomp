typedef unsigned int U;
typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct V4 { float x, y, z, w; };
union Vector { V4 v; Quad q; };
struct Ped {
    Byte pad0[48];
    Vector vec48;
    Byte pad1[72 - 64];
    U field72;
    Byte pad2[816 - 76];
    Byte field816[16];
};
struct Obj {
    Byte pad0[80];
    void* field80;
    Byte pad1[456 - 84];
    U f456;
    U f460;
    Byte pad2[860 - 460 - 4];
    U f860;
    Byte pad3[1716 - 864];
    void* field1716;
    float f1720;
    Byte pad4[3228 - 1724];
    float f3228;
};
extern "C" int fn_08908c10(Obj*, void*, int);
extern "C" int keepPed(Obj*);
extern "C" Ped* fn_08910020(Obj*);
extern "C" void fn_08923910(void*, void*, int);
extern "C" void fn_08960424(Obj*, int);
extern "C" int fn_08923d2c(void*, void*);
extern "C" void fn_08909a64(Obj*, Ped*, int, int, int);
extern "C" int fn_089244b8(void*, float, float);

extern "C" void fn_089094c8(Obj* self)
{
    if (fn_08908c10(self, self->field80, 0xac) ||
        fn_08908c10(self, self->field80, 0xda))
        return;
    if (keepPed(self)) {
        if (self->f460 & 0x2000u)
            self->f860 &= ~4u;
    }
    Vector local;
    if (fn_08910020(self)) {
        if ((Byte)((fn_08910020(self)->field72 & 0xeu) == 6)) {
            fn_08923910(fn_08910020(self)->field816, &local, 1);
        } else {
            Quad loc = static_cast<const volatile Vector*>(&fn_08910020(self)->vec48)->q;
            local.q = loc;
        }
        if (!keepPed(self))
            fn_08960424(self, 0x89);
        int r = fn_08923d2c(reinterpret_cast<Byte*>(self) + 816, &local);
        self->f456 = (self->f456 & ~0x400u) | ((U)(r & 1) << 10);
        if (self->field1716 != fn_08910020(self))
            fn_08909a64(self, fn_08910020(self), 1, 1, 0);
    } else if (keepPed(self)) {
        int r = fn_089244b8(reinterpret_cast<Byte*>(self) + 816, self->f1720, self->f3228);
        self->f456 = (self->f456 & ~0x400u) | ((U)(r & 1) << 10);
    } else {
        int r = fn_089244b8(reinterpret_cast<Byte*>(self) + 816, self->f1720, 0.0f);
        self->f456 = (self->f456 & ~0x400u) | ((U)(r & 1) << 10);
    }
}
