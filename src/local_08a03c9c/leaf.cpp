typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a03c9c(B* p0, U p1)
{
    B* end = ((B**)p0)[19];
    B* begin = ((B**)p0)[18];
    int count = (end - begin) / 0x110;
    for (int i = 0; i < count; ++i) {
        B* entry = begin + i * 0x110;
        if ((U)(entry + 0x10) == p1 || (U)(entry + 0x50) == p1 || (U)(entry + 0x90) == p1 || (U)(entry + 0xd0) == p1)
            return *(U*)entry;
    }
    return 0;
}
