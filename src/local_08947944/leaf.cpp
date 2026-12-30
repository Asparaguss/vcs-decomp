typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08947944(B* p0)
{
    U flag = (p0[0xd02] & 0x10) != 0;
    if (flag & 0xff) {
        B* p = ((B**)p0)[288];
        if (p) {
            if (((U*)p)[213] == 0)
                ((float*)p)[427] = 1.0f;
            else
                ((float*)p)[338] = 1.0f;
        }
    }
    p0[0xd02] = 0;
    ((U*)p0)[824] = 0;
}
