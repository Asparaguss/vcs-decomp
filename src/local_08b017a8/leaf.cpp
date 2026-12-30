typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b017a8(B* p0)
{
    U v = ((U *)p0)[213];
    if (v == 6 || v == 1 || v == 2 || v == 9 || v == 8)
        return 1;
    if (((short *)p0)[43] == 0xaa)
        return 1;
    return 0;
}
