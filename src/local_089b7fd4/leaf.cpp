typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089b7fd4(B* p0)
{
    U i = 0;
    B count = p0[4];
    B index = p0[0x90];
    while (i < count) {
        (p0 + index * 21 + i)[0x1060] = count;
        ++i;
    }
    (p0 + index)[0x108a] = 0;
}
