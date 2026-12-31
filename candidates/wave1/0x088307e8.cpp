// Computes an angle from two coordinates, returning zero for the origin.
struct S { char pad[16]; float a; float b; };

extern "C" float someFunc_088307e8(float, float);

extern "C" float angle_088307e8(const S* s)
{
    float y = -s->a;
    float x = s->b;
    if (y != 0.0f || x != 0.0f)
        return someFunc_088307e8(y, x);
    return 0.0f;
}
