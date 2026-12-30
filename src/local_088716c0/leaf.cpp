typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_088716c0(B* p0, U p1)
{
    int count = ((H *)p0)[2];
    int i = 0;
    if (i < count) {
        U *entry = *(U **)p0;
        do {
            if (entry[0] == p1)
                return i;
            if (entry[0] == 0x2a)
                return i;
            ++i;
            entry += 11;
        } while (i < count);
    }
    return (U)-1;
}
