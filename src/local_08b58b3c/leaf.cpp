typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b58b3c(B* p0, B* p1, U p2)
{
    if (p2 == 0)
        return 0;
    while (p2-- && *(signed char *)p0 == *(signed char *)p1 && p2 && *(signed char *)p0) {
        ++p0;
        ++p1;
    }
    return *p0 - *p1;
}
