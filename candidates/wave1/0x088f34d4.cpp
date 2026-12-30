extern char g_bfdc0[];
struct S { char pad[54]; unsigned short c; char rest[8]; };
extern "C" unsigned f_88f34d4(unsigned a0) {
    S* p = (S*)(g_bfdc0 + (a0 << 6));
    unsigned short v = p->c;
    unsigned r;
    if (v < 0xfffe) { p->c = v + 1; r = p->c; }
    else { p->c = 1; r = p->c; }
    return a0 | (r << 16);
}
