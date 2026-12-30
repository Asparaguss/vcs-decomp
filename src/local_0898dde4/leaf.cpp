typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898dde4(B* p0)
{
    U c = ((const H*)p0)[0x4d] != 0u;
    if ((c & 0xffu) != 0u) {
        return 0u;
    }
    int t = (int)((const H*)p0)[0x4b];
    if (t >= 0 && t < 4) {
        return ((const short*)p0)[0x15] != 0;
    }
    return 0u;
}
