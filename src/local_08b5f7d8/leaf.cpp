typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b5f7d8(B* p0)
{
    U x = *(U *)p0;
    U n;
    if (x & 7) {
        if (x & 1)
            return 0;
        if (x & 2) {
            *(U *)p0 = x >> 1;
            return 1;
        }
        *(U *)p0 = x >> 2;
        return 2;
    }
    n = 0;
    if (!(x & 0xffff)) {
        n = 16;
        x >>= 16;
    }
    if (!(x & 0xff)) {
        n += 8;
        x >>= 8;
    }
    if (!(x & 0xf)) {
        n += 4;
        x >>= 4;
    }
    if (!(x & 3)) {
        n += 2;
        x >>= 2;
    }
    if (!(x & 1)) {
        x >>= 1;
        ++n;
        if (!x)
            return 32;
    }
    *(U *)p0 = x;
    return n;
}
