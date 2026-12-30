typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b13b00(B* p0)
{
    U r = ((U*)p0)[2];
    U f = ((U*)r)[18];
    U match = (f & 0xe) == 6;
    if (match & 0xff) {
        U g = ((U*)r)[569];
        if (g == 2) {
            return 1;
        }
    }
    return 0;
}
