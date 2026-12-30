typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898d640(B* p0)
{
    int flag = ((H *)p0)[77] != 0;
    if ((flag & 0xff) != 0)
        return 0;
    int index = ((H *)p0)[75];
    if (index < 0 || index >= 4)
        return 0;
    int result = 0;
    if (((short *)p0)[19] != 0 && ((short *)p0)[44] == 0)
        result = 1;
    return result & 0xff;
}
