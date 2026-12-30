typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b66d74(B* p0, U p1)
{
    U v0;
    U a2 = ((U*)p0)[0];
    U a1 = (U)((int)(p1 - a2) / 48);
    U a2b = ((U*)p0)[2];
    if (a1 < a2b) {
        B* base = ((B**)p0)[1];
        v0 = a1 << 8;
        v0 = v0 + (U)base[a1];
    } else {
        v0 = (U)-1;
    }
    return v0;
}
