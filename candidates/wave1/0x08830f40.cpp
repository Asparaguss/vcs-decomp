// US VCS candidate. Provisional name.
typedef unsigned Word;
typedef unsigned char Byte;
struct E_8830f40 { unsigned char pad[4]; int field; unsigned char rest[344]; };
extern "C" unsigned char g_idx_8830f40;
extern "C" E_8830f40 g_arr_8830f40[];
struct S_8830f40 {
    unsigned char pad0[72];
    unsigned int f48;
    unsigned char pad1[558 - 76];
    unsigned short f22e;
    unsigned char pad2[700 - 560];
    int f2bc;
    unsigned char padb;
    unsigned char f2c1;
    unsigned char pad3[900 - 706];
    int f384;
};
__attribute__((weak)) inline Byte hasS_8830f40(S_8830f40* a0) {
    Word r = 0;
    int v = a0->f22e;
    if (v != 0 && v != 0xffff && (a0->f48 & 0x1f0) != 0x50) r = 1;
    return r;
}
extern "C" void* sub_15c2c8(void);
extern "C" int sub_31c934(void);
extern "C" void sub_5c424(int, int);
extern "C" void f_8830f40(S_8830f40* s0) {
    if (!hasS_8830f40(s0)) {
        if (!(sub_15c2c8() == s0 && g_arr_8830f40[g_idx_8830f40].field != 0)) {
            if (s0->f2bc == 0) {
                int t = s0->f2c1;
                if (t > 0) { s0->f2c1 = t - 1; return; }
                s0->f2c1 = ((unsigned short)sub_31c934() & 0x7f) + 150;
                unsigned m = s0->f2c1 & 7;
                if (m < 2) { s0->f2bc = 0x2d; }
                else if (m < 4) {
                    if (s0->f384 != 0) sub_5c424(s0->f384, 0x91);
                    s0->f2bc = 0x2d;
                } else {
                    if (s0->f384 != 0) sub_5c424(s0->f384, 0x91);
                }
            }
        }
    }
}
