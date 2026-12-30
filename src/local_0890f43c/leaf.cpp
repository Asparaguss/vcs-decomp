typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0890f43c(B* p0)
{
    U state = ((U *)p0)[557];
    if ((B)(state == 0x3a))
        return 0;
    if (state == 0x41)
        return 1;
    if (state != 0x2d)
        return 0;
    U flag = 0;
    if ((((U *)p0)[116] & 0x1000) && !(((U *)p0)[115] & 0x4000))
        flag = 1;
    return (B)flag;
}
