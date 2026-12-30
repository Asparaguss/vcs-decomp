typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898d1b8(B* p0)
{
    if ((B)(((H*)p0)[77] != 0))
        return 0;
    if (p0[0xa7] != 0)
        return 0;
    if (p0[0x9c] != 0)
        return 0;
    U result = 0;
    if (((short*)p0)[20] != 0 && ((short*)p0)[45] == 0)
        result = 1;
    return (B)result;
}
