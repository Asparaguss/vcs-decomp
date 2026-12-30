typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_089098ec(B* p0)
{
    int v = ((int *)p0)[0x22d];
    if (v == 0x37 || v == 0x3c || v == 0x11 || (((U *)p0)[115] & 0x2000) ||
        ((U *)p0)[194] == 0x2f || ((U *)p0)[194] == 0x2c || ((U *)p0)[194] == 0x0)
        return 0;
    return 1;
}
