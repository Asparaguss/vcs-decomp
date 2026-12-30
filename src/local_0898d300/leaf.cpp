typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0898d300(B* p0)
{
    int flag = ((H *)p0)[77] != 0;
    if (flag & 0xff)
        return 0;
    int result = 0;
    if (((short *)p0)[21] != 0) {
        if (((short *)p0)[46] == 0)
            result = 1;
    }
    return (short)(result & 0xff);
}
