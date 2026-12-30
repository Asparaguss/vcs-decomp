typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b5814c(U p0, U p1, U p2)
{
    B *d = (B *)p0;
    while (p2-- != 0) {
        *d = (B)p1;
        d++;
    }
    return p0;
}
