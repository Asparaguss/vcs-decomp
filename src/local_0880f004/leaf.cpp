typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0880f004(U p0, U p1)
{
    volatile H *q = (volatile H *)(p0 + p1 * 48);
    int n = q[0x14d];
    if (n < 0xfffe) {
        q[0x14d] = n + 1;
        return p1 | ((U)q[0x14d] << 16);
    } else {
        q[0x14d] = 1;
        return p1 | ((U)q[0x14d] << 16);
    }
}
