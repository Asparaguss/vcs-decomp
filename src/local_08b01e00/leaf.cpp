typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b01e00(B* p0)
{
    volatile U* q = ((volatile U**)p0)[0x58];
    U mask = 1u << 24;
    if ((B)((q[0x34] & mask) != 0))
        return 2;
    if ((B)((q[0x34] & (1u << 25)) != 0))
        return 3;
    if ((B)((q[0x34] & (1u << 26)) != 0))
        return 5;
    if ((B)((q[0x34] & (1u << 27)) != 0))
        return 4;
    return 1;
}
