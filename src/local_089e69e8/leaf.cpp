typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_089e69e8(B* p0, U p1, B* p2)
{
    U cur = ((U*)p0)[5];
    U base;
    U result;
    while ((int)p1 > 0 && ((volatile U*)p0)[10] < cur) {
        U flags = ((U*)cur)[2];
        --p1;
        if (!(flags & 1))
            p1 -= ((U*)cur)[5];
        cur -= 0x18;
    }
    if ((int)p1 > 0 || cur == (base = ((U*)p0)[10])) {
        result = 0;
    } else {
        int diff = (int)(cur - base);
        if ((int)p1 < 0) {
            result = 1;
            ((U*)p2)[23] = 0;
        } else {
            result = 1;
            ((int*)p2)[23] = diff / 0x18;
        }
    }
    return result;
}
