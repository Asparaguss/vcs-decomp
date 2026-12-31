extern char g_bfdc0[];
struct S { char pad[54]; unsigned short c; char rest[8]; };
extern "C" unsigned f_88f352c(unsigned a0) {
    unsigned idx = a0 & 0xffff;
    unsigned ret = 0xffffffffu;
    if (a0 == ret) return ret;
    unsigned tag = (a0 & 0xffff0000u) >> 16;
    S* p = (S*)(g_bfdc0 + (idx << 6));
    if (tag == p->c) return idx;
    return ret;
}
