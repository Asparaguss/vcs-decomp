typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_08b559ac(U p0, B* p1, U p2)
{
    signed char* d = (signed char*)p0;
    while (p2-- != 0)
    {
        signed char c = *(signed char*)p1;
        p1 = p1 + 1;
        *d = c;
        d = d + 1;
    }
}
