typedef int Quad __attribute__((mode(V4SF)));

extern "C" Quad* copyQuad_08830460(Quad* dst, const Quad* src)
{
    *dst = *src;
    return dst;
}
