typedef unsigned int U;
typedef unsigned char B;
struct Obj { B pad[0xd0]; };
struct Rect { float a, b, c, d, e; };
extern "C" {
void call_2c1cc8(Obj*);
void call_5d668(U, U);
void call_1cdb1c(void*, float, float, float, float);
void call_2f11fc(void*, void*);
void leaf_0890441c(Obj* x)
{
    call_2c1cc8(x);
    call_5d668(1, **(U**)((B*)x + 0xb8));
    int x0 = *(int*)((B*)x + 0xc);
    int y0 = *(int*)((B*)x + 0x10);
    int x1 = *(int*)((B*)x + 0x14);
    int y1 = *(int*)((B*)x + 0x18);
    int v;
    Rect tmp;
    call_1cdb1c(&tmp, (float)x0, (float)y0, (float)(x0 + x1), (float)(y0 + y1));
    int* p = (int*)((B*)x + 0x4c);
    v = *p;
    call_2f11fc(&tmp, &v);
}
}
