typedef unsigned int U;
typedef unsigned char B;
struct Obj { B pad[0xd0]; };
extern "C" {
extern char sym_3a19c0[];
extern char g_ctx;
void call_2c19d4(void*);
void call_362af0(void*, void*, void*);
Obj* leaf_08904258(Obj* x)
{
    call_2c19d4(x);
    *(void**)((B*)x + 0x24) = sym_3a19c0;
    char* ctx = &g_ctx;
    *(U*)((B*)x + 0xb8) = 0;
    char a, b;
    call_362af0((B*)x + 0xbc, ctx, &a);
    call_362af0((B*)x + 0xc8, ctx, &b);
    return x;
}
}
