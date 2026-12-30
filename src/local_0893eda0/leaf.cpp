typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" void leaf_0893eda0(B* p0, U p1)
{
    U t = ((U*)p0)[2];
    t += 0x10000;
    U a2 = p1 << 4;
    U a1 = a2 - p1;
    B* base = ((B**)t)[0x50];
    a1 = a1 << 2;
    a1 = a1 - a2;
    B* rec = base + a1;
    short v = ((short*)rec)[0xb];
    ((short*)rec)[0xb] = (short)(v + 1);
}
