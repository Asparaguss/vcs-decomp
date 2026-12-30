typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b6eec8(B* p0, U p1)
{
    int i = (int)p1 >> 8;
    if (i < 0 || i >= ((int *)p0)[2])
        return 0;
    if (((B **)p0)[1][i] == (p1 & 0xff))
        return *(U *)p0 + i * 48;
    return 0;
}
