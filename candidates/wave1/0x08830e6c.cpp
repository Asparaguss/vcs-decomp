// US VCS candidate. Provisional name.
struct S_8830e6c { unsigned char pad0[86]; short field56; };
extern "C" int g_count_8830e6c;
extern "C" int* g_array_8830e6c;
extern "C" int f_8830e6c(S_8830e6c* a0) {
    int idx = a0->field56;
    int r = 0;
    if (idx < g_count_8830e6c)
        r = g_array_8830e6c[idx];
    return r;
}
