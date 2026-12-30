typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b58294(U p0, U p1)
{
    U v0 = p0;
    U a1 = p1 & 0xffu;
    U a0 = *(unsigned char *)v0;
    while (a0 != 0u && a0 != a1) {
        v0 = v0 + 1u;
        a0 = *(unsigned char *)v0;
    }
    if (a0 != a1) {
        v0 = 0u;
    }
    return v0;
}
