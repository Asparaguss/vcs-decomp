extern char D1_88ab1a8[];
extern char D2_88ab1a8[];
extern int A_88ab1a8;
extern int B_88ab1a8;
extern "C" int call_2ea610(void*, int, int, int);
extern "C" void call_2ea8e0(int, void*, int);
extern "C" void call_2ea8d0();
extern "C" void f_88ab1a8() {
    if (A_88ab1a8) {
        if (call_2ea610(D1_88ab1a8, B_88ab1a8, 0, 1)) {
            call_2ea8e0(3, D2_88ab1a8, A_88ab1a8);
            call_2ea8d0();
        }
        B_88ab1a8 = 0;
        A_88ab1a8 = 0;
    }
}
