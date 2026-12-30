typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_088b6ed4(B* p0, U p1)
{
    int size = ((B **)p0)[4] - ((B **)p0)[3];
    U i = 0;
    if (i < (U)(size / 12)) {
        U count = size / 12;
        U *values = ((U **)p0)[9];
        do {
            if (p1 == *values)
                ((U *)p0)[12] = i;
            ++i;
            ++values;
        } while (i < count);
    }
}
