// Inferred accessor for complete US routine at 0x08830a28.
typedef unsigned Word;
union F2U { float f; Word u; };
extern "C" {
void copyVector_08830a28(Word* dst, const float* src) {
    F2U a;
    Word x, y, z;
    a.f = src[0]; x = a.u;
    a.f = src[1]; y = a.u;
    a.f = src[2]; z = a.u;
    dst[0] = x; dst[1] = y; dst[2] = z;
}
}
