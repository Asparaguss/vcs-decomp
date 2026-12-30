typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a3a754(U p0, U p1, B* p2, U p3, B* p4)
{
    U index = p3 - 1;
    B *base = (B *)p0 + index;
    B x = (B)p1;
    int offset = base[0x60];
    if (offset == 0xff)
        offset = 0;
    B start = (B)((p2[2] + offset) % 255);
    B end = (B)((p2[3] + offset) % 255);
    if (end < start) {
        if (x < end) {
            *p4 = (B)((short)x - start + 255);
            return 1;
        }
        if (x >= start) {
            *p4 = (B)(x - start);
            return 1;
        }
    } else {
        if (x >= start && x < end) {
            *p4 = (B)(x - start);
            return 1;
        }
    }
    return 0;
}
