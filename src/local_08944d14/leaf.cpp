typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08944d14(B* p0)
{
    float one;
    p0[0] = (B)3;
    p0[3] = (B)0;
    ((U*)p0)[1] = 0u;
    ((float*)p0)[5] = 0.0f;
    one = 1.0f;
    p0[2] = (B)3;
    ((float*)p0)[9] = one;
    ((float*)p0)[8] = one;
    ((float*)p0)[7] = one;
    ((float*)p0)[6] = one;
    return (U)p0;
}
