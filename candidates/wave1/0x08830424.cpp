// Linear blend between two bounds using a supplied fraction.
extern "C" float blendFraction_08830424(float, float);

extern "C" float blendBounds_08830424(float a, float b)
{
    float x = a;
    float y = b;
    return x + (y - x) * blendFraction_08830424(x, y);
}
