typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08b0d814(B* p0)
{
    p0[5] = 0;
    int i = 0;
    do {
        *(p0 + i + 6) = 0;
        ++i;
    } while (i < 4);
    i = 0;
    do {
        *(p0 + i + 10) = 0;
        ++i;
    } while (i < 6);
    ((U*)p0)[4] = 0;
    ((U*)p0)[5] = 0;
}
