typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Vec2 { float x; float y; };
extern "C" Vec2* setXY_08904c30(Vec2* p, float x, float y)
{
    p->x = x;
    p->y = y;
    return p;
}
