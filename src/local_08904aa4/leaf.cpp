typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08904aa4(B* p0, U p1)
{
    int i = (H)p1;
    if (i == 0xffff)
        return 0;
    if (i < 3) {
        if (i < 2) {
            if (i > 0)
                return ((U *)p0)[0] + i * 0x20 - 0x20;
            return ((U *)p0)[1] + i * 0x14;
        }
        return ((U *)p0)[2] + i * 0x60 - 0xc0;
    }
    return ((U *)p0)[3] + i * 0x80 - 0x180;
}
