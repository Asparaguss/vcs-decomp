struct G { char pad[156]; unsigned short a; unsigned short b; char pad2[2]; unsigned short c; };
extern G* g_104;
extern int g_1de8;
extern void** g_18;
extern "C" int sub_30d50c(void*);
extern "C" int f_88f2d04(int a0) {
    if (a0 == g_104->b) return 0x29;
    if (a0 == g_104->c) return 0x28;
    if (a0 == g_104->a) return 0x29;
    if (a0 == -1) return 0;
    void* p = 0;
    if (a0 < g_1de8) p = g_18[a0];
    return sub_30d50c(p);
}
