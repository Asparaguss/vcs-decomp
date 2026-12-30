typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08aa1128(U p0)
{
    U v = 0;
    int a = (int)p0;
    if (a != 0) {
        do {
            if ((a & 0xf) != 0xf) {
                v = v + 1u;
            }
            a = a >> 4;
        } while (a != 0);
    }
    return v;
}
