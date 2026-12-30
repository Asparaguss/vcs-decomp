typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_089f1eec(B* p0, float scalar0, float scalar1)
{
    float ratio = scalar0 / scalar1;
    U *u = (U *)p0;
    float *f = (float *)p0;
    u[1] = 0;
    u[2] = 0;
    u[0] = (255U << 24) | 255U;
    float zero = 0.0f;
    f[4] = zero;
    float x = f[4] + scalar0;
    f[9] = zero;
    f[10] = zero;
    float z = -0.5f;
    f[20] = zero;
    f[6] = zero;
    f[5] = ratio;
    float y = f[6] + scalar0;
    f[14] = ratio;
    f[15] = ratio;
    f[19] = ratio;
    f[7] = x;
    f[8] = z;
    f[11] = zero;
    f[12] = zero;
    f[13] = z;
    f[16] = y;
    f[17] = x;
    f[18] = z;
    f[21] = y;
    f[22] = zero;
    f[23] = z;
    return (U)p0;
}
