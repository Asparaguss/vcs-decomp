typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_08b0dc44(B* p0)
{
    const signed char* sb = (const signed char*)p0;
    int bit = (int)sb[0x265] & 1;
    if (bit != 0) {
        return 50.0f;
    }
    unsigned int v = (unsigned int)p0[0x1be];
    return (float)(int)v + 5.0f;
}
