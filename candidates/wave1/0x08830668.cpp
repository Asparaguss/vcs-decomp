// Copies a quad word and returns the destination.
typedef int Quad __attribute__((mode(V4SF)));

extern "C" Quad* copyQuad2_08830668(Quad* dst, const Quad* src)
{
    *dst = *src;
    return dst;
}
