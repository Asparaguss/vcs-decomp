typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_08a8ef4c(float scalar0)
{
    while (!(scalar0 < 180.0f))
        scalar0 = scalar0 - 360.0f;
    while (scalar0 < -180.0f)
        scalar0 = scalar0 + 360.0f;
    return scalar0;
}
