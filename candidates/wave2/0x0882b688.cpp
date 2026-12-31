typedef unsigned U;
typedef unsigned char Byte;
struct Method { short delta; short pad; void (*call)(void*, void*); };
struct Methods { Byte prefix[48]; Method m0; Method m1; };
struct Obj {
    Byte pad0[92];
    const Methods* methods;
    Byte pad1[320];
    U f1a0;
    U f1a4;
    U f1a8;
    Byte pad2[55];
    signed char f1e3;
};
extern const Methods vtable_0882b688;
extern "C" void call_02656f8(Obj*, void*, U);
extern "C" void call_02898c(Obj*);
Obj* f_0882b688(Obj* self, void* arg, U mode) {
    Obj* s = self;
    void* a = arg;
    Byte b = mode;
    call_02656f8(s, a, mode);
    s->methods = &vtable_0882b688;
    s->f1a0 = 0;
    s->f1a8 &= ~1u;
    if (b) {
        const Method* m = &s->methods->m0;
        m->call((Byte*)s + m->delta, a);
    } else {
        const Method* m = &s->methods->m1;
        m->call((Byte*)s + m->delta, a);
    }
    call_02898c(s);
    s->f1e3 = (signed char)(s->f1e3 & ~0x10);
    return s;
}
