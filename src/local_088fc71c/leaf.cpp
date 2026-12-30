typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_088fc71c(U p0, B* p1)
{
    U i = 0;
    if (p0 & 1) {
        p1[i++] = 0x63;
    }
    if (p0 & 2) {
        p1[i++] = 0x72;
    }
    if (p0 & 4) {
        p1[i++] = 0x6c;
    }
    *(B *)(i + (U)p1) = 0;
    return (U)p1;
}
