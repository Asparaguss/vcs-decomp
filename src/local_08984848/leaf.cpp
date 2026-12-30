typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08984848(B* p0)
{
    U *v = ((U **)p0)[12];
    U *q = v + 8;
    U empty = 1;
    if (q[1] != 0)
        empty = q[2] == 0;
    if ((B)empty) {
        q = v + 5;
        empty = 1;
        if (q[1] != 0)
            empty = q[2] == 0;
        if ((B)empty)
            return 0;
    }
    return (U)v;
}
