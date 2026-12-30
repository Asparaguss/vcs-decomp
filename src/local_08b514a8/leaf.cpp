typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" float leaf_08b514a8(B* p0)
{
    int* base = (int*)p0;
    int q = (base[52] - base[51]) / 20;
    float num = (float)base[54];
    float den = (float)q;
    if (q < 0) {
        den = den + 4294967296.0f;
    }
    float quot = num / den;
    float scale = (float)(base[49] - base[50] / 2);
    return quot * scale;
}
