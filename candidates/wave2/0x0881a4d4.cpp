typedef unsigned U;
struct G_4d4 { U flag; float v[7]; U w[3]; U extra; };
extern "C" {
extern G_4d4 g_4d4;
void startQueue(void*, void*, int, void*);
float helper_4d4(float, float);
void call_4d4(U, void*, void*, U, void*, U, float, float, float, float);
U f_4d4(void* self) {
    float p[4]; float q[4]; unsigned char bts[4];
    startQueue(self, (char*)self + 16, 12, &g_4d4);
    float f0 = g_4d4.v[0];
    float x = g_4d4.v[2];
    float f1 = g_4d4.v[1];
    if (x == -100.0f || x <= -250.0f) x = helper_4d4(f0, f1);
    float a=g_4d4.v[3]; float b=g_4d4.v[4]; float c=g_4d4.v[5]; float t=g_4d4.v[6];
    U fl=g_4d4.flag;
    if (t < 0.0f) t = 0.0f;
    if (fl == 0x11) {
        bts[0] = g_4d4.w[0]; bts[1] = g_4d4.w[1]; bts[2] = g_4d4.w[2]; bts[3] = 0xff;
    } else {
        bts[0] = 0; bts[1] = 0; bts[2] = 0; bts[3] = 0;
    }
    p[0] = f0;
    asm volatile("mov.s $f17, %0" : : "f"(x));
    p[1] = f1;
    float v;
    asm volatile("mov.s %0, %1" : "=f"(v) : "f"(t));
    asm volatile("swc1 $f17, 8($sp)" : : "m"(p[2]));

q[0] = a; q[1] = b;
U a3v = g_4d4.extra;
U a0v = fl & 0xffff;
q[2] = c;
void* pa = p; void* qa = q; void* ba = bts;
call_4d4(a0v, pa, qa, a3v, ba, 1, v, a, b, c);
return 0;

}
}
