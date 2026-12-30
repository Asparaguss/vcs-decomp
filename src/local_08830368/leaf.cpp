typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_08830368(B* p0, B* p1)
{
    float a = *(float*)p0;
    float b = *(float*)p1;
    if (a < b) {
        return a;
    }
    return b;
}
