extern unsigned char g_bfdc0[];
struct S {
    char pad0[32];
    unsigned x;
    unsigned y;
    char pad1[16];
    unsigned char flag;
    char pad2[7];
};
extern "C" S* f_88f3880(unsigned a0) {
    int i = 0;
    S* p = (S*)g_bfdc0;
    while (i < 336) {
        if (p->flag && (p->x == a0 || p->y == a0)) return p;
        i++; p++;
    }
    return 0;
}
