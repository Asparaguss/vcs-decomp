typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089bb208(B* p0, U p1, U p2)
{
    B flag = (B)p2;
    H i = 0;
    H c;
    while (i < 0x100 && (c = ((H*)p1)[i]) != 0) {
        ((H*)p0 + i)[12] = c;
        ++i;
    }
    ((H*)p0 + i)[12] = 0;
    p0[0x218] = flag;
}
