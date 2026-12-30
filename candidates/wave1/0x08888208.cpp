extern "C" {
int  test_2a7b88();
void release_2a7af4(unsigned);
void call_203260();
void call_130db0();
void call_13041c();
}
typedef unsigned char B;

extern "C" void f_08888208(B* p0)
{
    if (p0[0] && !p0[2] && p0[1400] == 2) {
        while (test_2a7b88()) {
            release_2a7af4(0);
            call_203260();
            call_130db0();
            call_13041c();
        }
        p0[1398] = 0x71;
    }
}
