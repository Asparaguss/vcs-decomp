typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a59500(B* p0, U p1)
{
    p1 = (B)p1;
    if (((U*)p0)[213] == 2 && (((U*)p0)[59] & 0x100)) {
        if (p1)
            return 0xd0;
        return 0xd1;
    }
    if (p1)
        return 0xc2;
    return 0xc3;
}
