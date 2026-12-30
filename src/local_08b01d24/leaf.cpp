typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_08b01d24(U p0, U p1, float scalar0)
{
    if (p1 == 1 || p1 == 2) {
        if (scalar0 < 70.0f)
            return -1.0f;
        if (scalar0 < 80.0f)
            return scalar0 - 70.0f;
        if (scalar0 < 70.0f)
            return -1.0f;
        return scalar0 + 70.0f;
    }
    if (scalar0 < 80.0f)
        return -1.0f;
    return scalar0 - 80.0f;
}
