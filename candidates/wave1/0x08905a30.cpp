// Assigns a 16-byte aligned value loaded from the source object into the
// destination's vector field at offset 48.
typedef int Vec4 __attribute__((mode(V4SF)));
extern "C" void assignVector_08905a30(unsigned char* self, unsigned char* source)
{
    *(Vec4*)(self + 48) = *(Vec4*)source;
}
