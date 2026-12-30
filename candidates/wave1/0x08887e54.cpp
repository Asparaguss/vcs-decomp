// US VCS teardown guard. Names are provisional.
extern "C" {
int  test_2a7b88();
void release_2a7af4(unsigned);
}
typedef unsigned char B;

extern "C" void f_08887e54(B* p0)
{
    if (p0[0]) {
        if (test_2a7b88())
            release_2a7af4(0);
        p0[0] = 0;
    }
}
