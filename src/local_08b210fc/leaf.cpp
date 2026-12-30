typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b210fc(U p0)
{
    short count = 0;
    for (short i = 0; i < 20; ++i) {
        if (((U *)p0)[i * 3] != 0)
            ++count;
    }
    return (H)count;
}
