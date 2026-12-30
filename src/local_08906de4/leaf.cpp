typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08906de4(B* p0)
{
    if (((int *)p0)[557] >= 0x29 ||
        (((U *)p0)[114] & 0x1000) ||
        (((U *)p0)[114] & 0x2000) ||
        ((float *)p0)[313] <= 0.0f)
        return 0;
    return 1;
}
