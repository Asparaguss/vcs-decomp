typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089ba65c(B* p0)
{
    ((U *)p0)[0x241c / 4] = 0;
    ((U *)p0)[0x8 / 4] = 0;
    ((U *)p0)[0xc / 4] = 0;
    ((U *)p0)[0x2424 / 4] = 0;
    ((U *)p0)[0x14 / 4] = 0;
    int i = 0;
    H *p = (H *)p0;
    do {
        p[0x243c / 2] = 0;
        p[0x263c / 2] = 0;
        p[0x283c / 2] = 0;
        ++i;
        ++p;
    } while (i < 0x100);
    ((U *)p0)[0x2a3c / 4] = 0;
    ((U *)p0)[0x2a40 / 4] = 0;
    ((U *)p0)[0x2a44 / 4] = 0;
    p0[0x2a48] = 0;
    p0[0x2a49] = 0;
    ((float *)p0)[0x2a4c / 4] = 1.0f;
    ((U *)p0)[0x2a50 / 4] = 0;
    ((U *)p0)[0x2a54 / 4] = 0;
    ((U *)p0)[0x2a64 / 4] = 0;
    ((U *)p0)[0x2a58 / 4] = 0;
    ((U *)p0)[0x2a5c / 4] = 0;
    ((U *)p0)[0x2a60 / 4] = 0;
    int j = 0;
    do {
        ((H *)p0)[0x18 / 2] = 0;
        ++j;
        p0 += 2;
    } while (j < 0x100);
}
