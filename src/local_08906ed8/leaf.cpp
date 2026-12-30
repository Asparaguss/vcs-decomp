typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08906ed8(B* p0)
{
    int v = ((int*)p0)[557];
    if (v >= 0x29 || v == 0x16 || v == 0x10 || v == 0x11 || v == 0x1f || v == 0xc || v == 2 || v == 0x27)
        return 0;
    return 1;
}
