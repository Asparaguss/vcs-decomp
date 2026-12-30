typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_0893ee30(B* p0, U p1)
{
    U a0 = ((U*)p0)[2];
    a0 = a0 + 0x10000;
    U a2 = p1 << 4;
    U a1 = a2 - p1;
    a0 = ((U*)a0)[80];
    a1 = a1 << 2;
    a1 = a1 - a2;
    a0 = a0 + a1;
    ((short*)a0)[11] = (short)(((short*)a0)[11] - 1);
}
