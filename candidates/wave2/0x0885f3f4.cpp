typedef unsigned char Byte;
typedef int Quad __attribute__((mode(V4SF)));
struct Matrix { Quad rows[4]; };
struct Method { short adjust; short pad; void* (*call)(void*); };
struct Obj { Byte base[36]; Byte* methods; int active; };
extern "C" {
int sub_08807b39c(void* p);
void* func_885f3f4(void* objv, const Matrix* src)
{
    Obj* obj = static_cast<Obj*>(objv);
    if (!obj->active) return 0;
    Method* method = reinterpret_cast<Method*>(obj->methods + 32);
    void* result = method->call(reinterpret_cast<Byte*>(obj) + method->adjust);
    Byte* owner = *(Byte**)(reinterpret_cast<Byte*>(result) + 4);
    const Quad* in = reinterpret_cast<const Quad*>(src);
    Quad a = in[0], b = in[1], c = in[2], d = in[3];
    volatile Quad* out = reinterpret_cast<volatile Quad*>(owner + 16);
    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
    sub_08807b39c(result);
    return result;
}
}
