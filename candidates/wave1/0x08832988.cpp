// US VCS candidate. Provisional name.
struct S_8832988 { unsigned char pad[1653]; signed char f; };
extern "C" void f_8832988(S_8832988* a0, unsigned char v) {
    a0->f = (a0->f & ~8) | ((v & 1) << 3);
}
