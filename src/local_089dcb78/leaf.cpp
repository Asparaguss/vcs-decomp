typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_089dcb78(B* p0)
{
    ((U *)p0)[28] += ((U *)p0)[29];
    short *s = (short *)(p0 + 0x26);
    short *d = (short *)(p0 + 0x20);
    short x = s[0];
    short y = s[1];
    short z = s[2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
    d = (short *)(p0 + 0x2c);
    x = d[0];
    y = d[1];
    z = d[2];
    s[0] = x;
    s[1] = y;
    s[2] = z;
    s = (short *)(p0 + 0x32);
    x = s[0];
    y = s[1];
    z = s[2];
    d[0] = x;
    d[1] = y;
    d[2] = z;
}
