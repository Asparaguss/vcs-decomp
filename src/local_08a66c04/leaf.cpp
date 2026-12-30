typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a66c04(B* p0, U p1)
{
    if ((B)((((U *)p0)[18] & 0x10000) != 0) == 0)
        return 0;
    else {
        int i = 0;
        int count = p0[0x136];
        for (; i < count; ++i, p0 += 4) {
            if (((U *)p0)[60] == p1)
                return 1;
        }
    }
    return 0;
}
