typedef unsigned int U; typedef unsigned char B;
struct Offset { float x; float y; };
extern "C" bool diffOffset_08904c6c(const Offset* a, const Offset* b)
{
    bool same = a->x == b->x && a->y == b->y;
    return !same;
}
