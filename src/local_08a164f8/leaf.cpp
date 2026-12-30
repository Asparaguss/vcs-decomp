typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a164f8(B* p0)
{
    if (*(int *)p0 == 4)
        ((B **)p0)[1][5] |= 1;
    return *(int *)p0 < 4 || (((B **)p0)[1][5] & 1);
}
