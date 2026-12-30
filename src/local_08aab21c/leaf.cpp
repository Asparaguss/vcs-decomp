typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08aab21c(U p0, U p1)
{
    const B *s = (const B *)p0;
    U h = 0;
    while (p1--) {
        h += *s++;
        h += h << 10;
        h ^= h >> 6;
    }
    h += h << 3;
    h ^= h >> 11;
    h += h << 15;
    return h;
}
