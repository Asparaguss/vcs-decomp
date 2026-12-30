typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08831bf8(B* p0)
{
    int i = 0;
    do {
        ((float*)p0)[380] = 1.0f;
        ((float*)p0)[388] = 0.0f;
        ((float*)p0)[401] = 0.0f;
        ((U*)p0)[473] = 0u;
        i = i + 1;
        p0 = p0 + 4;
    } while (i < 4);
}
