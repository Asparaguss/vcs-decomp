typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08887a68(U p0, U p1)
{
    U value0 = ((U)p0 + 4);
    U value1 = ((U)p1 << 2);
    U value2 = (value0 + value1);
    return *(U*)(value2 + 0);
}
