typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" U leaf_08b35604(B* p0, B* p1)
{
    float z = ((float *)p1)[2];
    if (z < ((float *)p0)[14]) return 0;
    if (!(z <= ((float *)p0)[24])) return 0;
    float dx = ((float *)p1)[0] - ((float *)p0)[12];
    float dy = ((float *)p1)[1] - ((float *)p0)[13];
    float u = dx * ((float *)p0)[20] + dy * ((float *)p0)[21];
    if (u < 0.0f) return 0;
    if (!(u <= ((float *)p0)[32])) return 0;
    float v = dx * ((float *)p0)[22] + dy * ((float *)p0)[23];
    if (v < 0.0f) return 0;
    if (!(v <= ((float *)p0)[33])) return 0;
    return 1;
}
