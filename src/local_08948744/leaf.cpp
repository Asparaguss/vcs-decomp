typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08948744(B* p0)
{
    B* p = ((B**)p0)[20];
    p = ((B**)p)[6];
    p = *(B**)p;
    while (p) {
        U flags = ((U*)p)[2];
        if ((B)((flags & 0x40000) != 0) && !(B)((flags & 0x10) != 0))
            return 1;
        p = *(B**)p;
    }
    return 0;
}
