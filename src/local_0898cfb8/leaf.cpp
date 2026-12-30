typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898cfb8(B* p0)
{
    U flag = ((H *)p0)[77] != 0;
    if (flag & 0xff)
        return 0;
    U result = 0;
    if (((short *)p0)[22] != 0 && ((short *)p0)[47] == 0)
        result = 1;
    return result & 0xff;
}
