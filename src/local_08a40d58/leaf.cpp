typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a40d58(B* p0)
{
    U v = ((U*)p0)[1];
    if (v == 0x1c || v == 0x1d || v == 0x23 || v == 0x17 || v == 0x16 || v == 0x15 || v == 0x1e || v == 0x1f || v == 0x22 || v == 0x25 || v == 0x21)
        return 1;
    return 0;
}
