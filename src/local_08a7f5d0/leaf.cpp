typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08a7f5d0(B* p0, B* p1)
{
    B* q = p1 + 0x20;
    ((int*)p0)[0] = ((short*)q)[7];
    ((int*)p0)[1] = ((short*)q)[4];
    ((int*)p0)[2] = ((short*)q)[1];
    ((int*)p0)[3] = ((short*)q)[10];
    ((U*)p0)[4] = ((U*)p1)[29];
    ((U*)p0)[5] = ((U*)p1)[28];
    ((int*)p0)[6] = ((short*)q)[6];
    ((int*)p0)[7] = ((short*)q)[3];
    ((int*)p0)[8] = ((short*)q)[0];
    ((int*)p0)[9] = ((short*)q)[9];
    ((signed char*)p0)[0x2c] = ((signed char*)q)[0x11];
    ((signed char*)p0)[0x2d] = ((signed char*)q)[0x0b];
    ((signed char*)p0)[0x2e] = ((signed char*)q)[0x05];
    ((signed char*)p0)[0x2f] = ((signed char*)q)[0x17];
    ((signed char*)p0)[0x30] = ((signed char*)q)[0x10];
    ((signed char*)p0)[0x31] = ((signed char*)q)[0x16];
    ((signed char*)p0)[0x32] = ((signed char*)q)[0x0a];
    ((signed char*)p0)[0x33] = ((signed char*)q)[0x04];
    ((signed char*)p0)[0x34] = ((signed char*)p1)[0x97];
    ((signed char*)p0)[0x35] = (signed char)(int)((float*)p1)[34];
    ((signed char*)p0)[0x36] = ((signed char*)p1)[0x95];
    ((signed char*)p0)[0x37] = ((signed char*)p1)[0x94];
    return (U)p0;
}
