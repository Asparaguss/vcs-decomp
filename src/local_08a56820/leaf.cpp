typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08a56820(B* p0, U p1, U p2)
{
    if (p1 == 0) {
        ((U*)p0)[16] = p2;
        *(U *)(p0 + 0x44) |= 1;
    } else if (p1 == 1) {
        ((U*)p0)[16] = 0;
        *(U *)(p0 + 0x44) |= 2;
    } else if (p1 == 2) {
        ((U*)p0)[16] = 0;
        *(U *)(p0 + 0x44) |= 4;
    } else if (p1 == 3) {
        ((U*)p0)[16] = 0;
        *(U *)(p0 + 0x44) |= 8;
    }
}
