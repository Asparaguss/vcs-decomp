struct S { char pad[12]; void* p; };
extern "C" void sub_2ba2c0(void*);
extern char g_3a0054fc;
extern "C" void f_88f8664(S* a0, unsigned a1) {
    if (a0) {
        a0->p = &g_3a0054fc;
        if (a1 & 1) sub_2ba2c0(a0);
    }
}
