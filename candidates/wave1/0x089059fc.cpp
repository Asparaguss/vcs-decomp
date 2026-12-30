// Copies a 16-byte vector and returns the destination pointer.
typedef int Vec4 __attribute__((mode(V4SF)));
extern "C" void* copyVec4_089059fc(void* dst, const void* src)
{
    *(Vec4*)dst = *(const Vec4*)src;
    return dst;
}
