typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_089e6878(B* p0)
{
    U flags = ((U *)p0)[2];
    if (flags & 1)
        return (U)-1;
    flags &= 2;
    if (flags)
        ((U *)p0)[3] = *(U *)((U *)p0)[4];
    U *q = (U *)((U *)p0)[0];
    U pos = ((U *)p0)[3];
    q = (U *)q[-1];
    q = (U *)q[3];
    return (int)(pos - q[3]) / 4 - 1;
}
