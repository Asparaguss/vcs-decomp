typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_089846e0(B* p0)
{
    B* node = ((B**)p0)[6];
    while (node) {
        if ((node && ((U*)node)[5] == 1 ? node : (B*)0) != 0)
            return (U)(node && ((U*)node)[5] == 1 ? node : (B*)0);
        node = ((B**)node)[12];
    }
    return 0;
}
