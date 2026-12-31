extern char g_bfdc0[];
extern unsigned g_c3180[];
extern unsigned short g_idx;
extern "C" void f_88f347c(unsigned a0) {
    unsigned short* p = (unsigned short*)(g_bfdc0 + (a0 << 6));
    g_c3180[g_idx] = a0 | (p[27] << 16);
    g_idx = g_idx + 1;
    if (g_idx >= 20) g_idx = 0;
}
