typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08ae3e80(B* p0)
{
    if (p0) {
        if ((((U*)p0)[18] & 0x1f0) == 0x50)
            return 1;
        int flags = ((signed char*)p0)[0x269];
        if (flags & 4)
            return 1;
        return 0;
    }
    return 1;
}
