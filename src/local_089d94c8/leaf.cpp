typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089d94c8(B* p0)
{
    ((float*)p0)[497] = 0.0f;
    B* a1 = (B*)((U*)p0)[88];
    float f = ((float*)a1)[38];
    f = f * 0.5f;
    f = f / 1000.0f;
    p0[0x3b6] = 0;
    p0[0x3b7] = 0;
    p0[0x3b8] = 0;
    p0[0x3b9] = 0;
    ((float*)p0)[55] = f;
}
