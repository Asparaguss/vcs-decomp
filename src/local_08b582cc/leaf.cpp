typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" int leaf_08b582cc(B* p0, B* p1)
{
    while (*(char*)p0 != 0 && *(char*)p0 == *(char*)p1) {
        ++p0;
        ++p1;
    }
    return (int)*p0 - (int)*p1;
}
