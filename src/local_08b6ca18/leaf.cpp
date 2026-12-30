typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b6ca18(B* p0, B* p1, B* p2)
{
    B* end0 = ((B**)p0)[1] + ((U*)p0)[0];
    if (p2 != end0) {
        B* begin1 = ((B**)p1)[1];
        B* end1 = begin1 + ((U*)p1)[0];
        do {
            B* it = begin1;
            if (it != end1) {
                signed char c = *(signed char*)p2;
                do {
                    if (c == *(signed char*)it)
                        return (U)p2;
                    ++it;
                } while (it != end1);
            }
            ++p2;
        } while (p2 != end0);
    }
    return (U)p2;
}
