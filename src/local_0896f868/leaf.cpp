typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0896f868(B* p0, U p1)
{
    if (p0[0x77]) {
        if (p1 == 0xc2 || p1 == 0xf1 || p1 == (U)-0x3be || p1 == (U)-0x3c6 || p1 == (U)-0x3b6 || p1 == 0xed || p1 == 0xea || p1 == 0xdc || p1 == 0xd8 || p1 == 0xf6)
            return 0;
        return 1;
    } else if (p0[0x78]) {
        if (p1 == 0xc2 || p1 == 0xe3 || p1 == 0xea || p1 == 0xc1 || p1 == 0xf6 || p1 == 0xda || p1 == 0xcf)
            return 1;
        return 0;
    }
    return 1;
}
