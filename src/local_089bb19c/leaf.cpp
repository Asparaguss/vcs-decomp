typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089bb19c(B* p0, U p1)
{
    U raw = p1;
    int v = (short)raw;
    ((short *)p0)[0x1216] = (short)raw;
    if (v == 10) {
        U x = 4;
        U y = 40;
        p0[0x2bcd] = x;
        p0[0x2bce] = y;
    } else if (v == 11) {
        U x = 4;
        U y = 40;
        p0[0x2bd0] = x;
        p0[0x2bd1] = y;
    }
}
