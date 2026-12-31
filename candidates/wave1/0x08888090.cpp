extern "C" {
void call_182064(unsigned);
void release_2a7af4(unsigned);
void call_203260();
void call_130db0();
void call_13041c();
int  test_2a7b88();
void call_2a7b30(unsigned);
void call_2a79a4(void*, int, int, int, int);
void call_086144(int, int, int, int);
}
extern unsigned char sym_01f3f0[];
typedef unsigned char B;
extern "C" void f_08888090(B* p0, unsigned v)
{
    int s2 = v & 0xff;
    if (p0[0] && !p0[2] && s2 < 112 && p0[1400] == 2) {
        call_182064((unsigned)sym_01f3f0);
        release_2a7af4(0);
        for (int s1 = 0; s1 < 5; ++s1) {
            call_203260();
            call_130db0();
            call_13041c();
        }
        while (test_2a7b88()) {
            call_2a7b30(0);
            call_203260();
            call_130db0();
            call_13041c();
        }
        call_2a79a4(p0 + 4, s2, 0, 1, 1);
        call_086144(0x7f, 0x3f, 0x1e, 1);
        p0[1398] = s2;
    }
}
