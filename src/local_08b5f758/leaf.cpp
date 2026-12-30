typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b5f758(U p0)
{
    U n = 0;
    if (!(p0 & (0xffffU << 16))) {
        n = 16;
        p0 <<= 16;
    }
    if (!(p0 & (0xffU << 24))) {
        n += 8;
        p0 <<= 8;
    }
    if (!(p0 & (0xfU << 28))) {
        n += 4;
        p0 <<= 4;
    }
    if (!(p0 & (3U << 30))) {
        n += 2;
        p0 <<= 2;
    }
    if (!(p0 & (1U << 31))) {
        ++n;
        if (!(p0 & (1U << 30)))
            return 32;
    }
    return n;
}
