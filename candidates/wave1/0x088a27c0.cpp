typedef unsigned int U;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" U copyQuad(Quad* out,const Quad* in){
    *out=*in;
    return (U)out;
}
