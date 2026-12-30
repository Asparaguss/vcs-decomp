typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Vec3 { float x; float y; float z; };
extern "C" Vec3* setXYZ_08904e70(Vec3* p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
    return p;
}
