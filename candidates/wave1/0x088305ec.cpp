// Copies the three components of a vector and returns the destination.
struct V3 { float x, y, z; };

extern "C" V3* copy3_088305ec(V3* dst, const V3* src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    return dst;
}
