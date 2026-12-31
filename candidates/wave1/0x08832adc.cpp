// US VCS candidate. Provisional name.
struct S_8832adc { unsigned char pad[1664]; int f680; int f684; };
extern "C" int g_8832adc;
extern "C" void f_8832adc(S_8832adc* a0, unsigned a1, unsigned char a2) {
    int base = g_8832adc;
    if (a1 < 1000) a1 = 1000;
    if (a2 == 0) {
        a0->f684 = base;
        base += a1;
    } else {
        base -= 500;
        a0->f684 = base;
        base += a1;
    }
    a0->f680 = base;
}
