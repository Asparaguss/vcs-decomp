extern char sym_880c164[4096];
extern "C" int sub_2b2c(int, int);
extern "C" int sub_354294(char*, int);
extern "C" void sub_99420(int, int, void*);
extern "C" void sub_2de0(int, void*, int);
extern "C" void sub_282c(int, int);
extern "C" void sub_2e68(int, void*);
extern "C" void sub_3904(int, int);

extern "C" void f_880c164(int a0)
{
    int s4 = sub_2b2c(a0, -1);
    int s3 = 1;
    int s2;
    while ((s2 = sub_354294((char*)s4, '?')) != 0) {
        sub_99420(a0, 3, sym_880c164);
        sub_2de0(a0, (void*)s4, s2 - s4);
        sub_282c(a0, 1);
        s4 = s2 + 1;
        s3 += 2;
    }
    sub_2e68(a0, (void*)s4);
    sub_3904(a0, s3);
}
