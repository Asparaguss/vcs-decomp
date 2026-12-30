typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089bb368(B* p0)
{
    U count = ((U *)p0)[2808];
    B value = p0[0x2bd5];
    if (count == 0) {
        if (value < 0xd1) {
            p0[0x2bd5] = value + 8;
            if (p0[0x2bd5] > 0xd1)
                p0[0x2bd5] = 0xd1;
        }
    } else {
        ((U *)p0)[2808] = count - 1;
        if (value > 0x64) {
            p0[0x2bd5] = value - 8;
            if (p0[0x2bd5] < 0x64)
                p0[0x2bd5] = 0x64;
        }
    }
}
