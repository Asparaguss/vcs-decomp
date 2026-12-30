typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b72ea8(B* p0, U p1)
{
    U base = ((U*)p0)[0];
    U idx = (U)((int)(p1 - base) / 0x60);
    U count = ((U*)p0)[2];
    if (idx < count) {
        B* e = ((B**)p0)[1] + idx;
        return (idx << 8) + (U)e[0];
    }
    return (U)-1;
}
