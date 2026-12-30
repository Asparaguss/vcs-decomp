typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a36468(U p0, U p1, U p2)
{
    if (p0 < p1 || p2 < p0)
        return 0;
    if (p0 < p1 + 500U)
        return (B)(((p0 - p1) * 255U) / 500U);
    if (p2 - 500U < p0)
        return (B)(((p2 - p0) * 255U) / 500U);
    return 255;
}
