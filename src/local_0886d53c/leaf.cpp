typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0886d53c(B* p0, U p1)
{
    U n = *(U*)p0;
    while (n) {
        U m = *(U*)((B*)n + 8) & p1;
        if (((U)(0u < m) & 0xffu) != 0)
            return n;
        n = *(U*)n;
    }
    return 0;
}
