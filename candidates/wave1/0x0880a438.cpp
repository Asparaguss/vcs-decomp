extern char sym1_880a438[4096];
extern unsigned char sym2_880a438[4096];
extern float g_880a438;
extern "C" void f_880a438(unsigned char* a0, int a1, unsigned int a2, int a3)
{
    int t1 = a3 & 0xff;
    unsigned char t0 = a0[4];
    int* p;
    p = (int*)(sym1_880a438 + a1 * 4);
    if (t1 != 0) t0 = a0[5];
    if (a2 >= 128) a2 = 0x7f;
    unsigned int prod = a2 * t0;
    if (a1 == 0x16 || a1 == 0x17 || a1 == 0x18 || a1 == 0x19 || a1 == 0x1a) {
        int flag = (sym2_880a438[2651] != 0) & 0xff;
        if (flag) {
            p[0xac] = (prod * a0[6]) / 0x5358;
            p[0x90] = 0x40;
            return;
        }
        p[0xac] = prod / 0x7f;
        return;
    }
    if (p[0x20] == 3) {
        p[0xac] = prod / 0xa8;
    } else {
        unsigned int q = prod * a0[6];
        if (p[0x3c] == 0) {
            p[0xac] = (int)((float)q * g_880a438 / 21336.0f);
            return;
        }
        p[0xac] = q / 0x5358;
    }
}
