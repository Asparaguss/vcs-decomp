typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_0886d4f4(B* p0, U p1)
{
    U v0 = *(U*)(((U*)p0)[6]);
    while (v0 != 0) {
        U a = ((U*)v0)[2] & p1;
        U f = (U)(a != 0);
        if ((f & 0xffU) != 0) {
            return v0;
        }
        v0 = *(U*)v0;
    }
    return 0;
}
