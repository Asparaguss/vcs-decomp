typedef unsigned U;

struct G_8f4 { U flag; float v[7]; };

extern "C" {
extern G_8f4 g_8f4;
extern void* ctx_8f4;
void startQueue(void*, void*, int, void*);
void call_8f4(void*, U, void*, void*, float);

U f_8f4(void* self) {
    float c[4]; float d[4]; float a[4]; float b[4];
    startQueue(self, (char*)self + 16, 8, &g_8f4);
    U flag = g_8f4.flag & 0xff;
    float v0 = g_8f4.v[0]; float v1 = g_8f4.v[1]; float v2 = g_8f4.v[2];
    a[0]=v0; a[1]=v1; a[2]=v2;
    float* pa = a;
    float v3 = g_8f4.v[3]; float v4 = g_8f4.v[4]; float v5 = g_8f4.v[5];
    b[0]=v3; b[1]=v4; b[2]=v5;
    float* pb = b;
    float w = g_8f4.v[6];
    void* t = ctx_8f4;
    asm volatile(
       "lv.q C000, 0(%0)\n"
       "sv.q C000, 0($29)\n"
       "lv.q C000, 0(%1)\n"
       : : "r"(pa), "r"(pb) : "$4","$6","$12","memory");
    float* pd = d;
    asm volatile(
       "sv.q C000, 0(%0)\n"
       : : "r"(pd) : "memory");
    call_8f4(t, flag, c, d, w);
    return 0;
}
}
