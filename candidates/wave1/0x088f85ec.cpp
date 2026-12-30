struct S { char pad[40]; int* p; };
extern "C" int f_88f85ec(S* s) {
    int* p = s->p;
    return p ? *p : 0;
}
