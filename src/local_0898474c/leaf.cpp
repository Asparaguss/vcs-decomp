typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898474c(B* p0)
{
    while (p0) {
        if ((p0 && !((U *)p0)[5] ? p0 : (B *)0) != 0)
            return (U)(p0 && !((U *)p0)[5] ? p0 : (B *)0);
        p0 = ((B **)p0)[4];
    }
    return 0;
}
