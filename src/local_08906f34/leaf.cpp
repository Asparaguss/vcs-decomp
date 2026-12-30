typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08906f34(B* p0)
{
    U v = ((U*)p0)[557];
    if (v == 0x39 || v == 0x3a || v == 0x41 || v == 0x3d || v == 0x3b || v == 0x3e)
        return 0;
    return 1;
}
