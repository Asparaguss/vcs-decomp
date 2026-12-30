typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08887b30(U p0, U p1)
{
    H *s = (H *)p1;
    H *d = (H *)p0;
    H t = *d;
    H c = *s;
    while (t != 0)
    {
        ++d;
        t = *d;
    }
    while (c != 0)
    {
        t = *s++;
        *d++ = t;
        c = *s;
    }
    *d = 0;
    return p0;
}
