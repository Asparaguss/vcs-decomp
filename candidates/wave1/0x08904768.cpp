typedef unsigned int U;
typedef unsigned char B;
struct Obj { B pad[0xd0]; };
extern "C" {
void call_2aafc8();
void* call_2aaca4(void*);
void call_2aaf5c(void*);
void* call_261c4c(void*, void*);
void call_2aafe8();
void leaf_08904768(Obj* x)
{
    call_2aafc8();
    call_2aaf5c(call_2aaca4(*(void**)((B*)x + 0xbc)));
    void* p = *(void**)((B*)x + 0xc8);
    void* v = call_261c4c(p, p);
    *(void**)((B*)x + 0xb8) = v;
    call_2aafe8();
}
}
