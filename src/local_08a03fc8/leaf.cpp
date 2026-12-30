typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a03fc8(U p0, B* p1)
{
    U *end = ((U **)p1)[1];
    U *it = ((U **)p1)[0];
    int count = (int)((U)end - (U)it) / 4;
    for (int i = 0; i < count; ++i, ++it) {
        U entry = *it;
        if (*(U *)entry == p0)
            return entry;
    }
    return 0;
}
