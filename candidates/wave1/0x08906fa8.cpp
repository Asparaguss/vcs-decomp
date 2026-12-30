typedef unsigned int U; typedef unsigned char B;
static inline U h(U v)
{
    U r = 0;
    if (v == 0x2b || v == 0x2c) { r = 1; }
    return r & 0xff;
}
extern "C" U leaf_08906fa8(B* p0)
{
    U v = ((U*)p0)[557];
    if (v == 1 || v == 9 || v == 8 || v == 0 || v == 0x16 || v == 0x10 || v == 0x11 || h(v))
        return 1;
    return 0;
}
