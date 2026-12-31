extern unsigned g_c3180[];
extern "C" int f_88f2d9c(unsigned a0) {
    unsigned i = 0;
    while (i < 20) {
        if (g_c3180[i] == a0) { g_c3180[i] = 0; return 1; }
        i++;
    }
    return 0;
}
