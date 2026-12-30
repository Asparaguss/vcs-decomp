typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b01038(B* p0)
{
    if ((B)((((U **)p0)[0x58][0x34] & 0x800) != 0)) {
        if (!((signed char *)p0)[0x22c] || !((signed char *)p0)[0x22d])
            return 1;
        return 0;
    }
    return 1;
}
