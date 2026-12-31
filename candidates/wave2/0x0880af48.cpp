extern char gp_sym1_880af48;
extern char gp_sym2_880af48;
extern char gp_sym3_880af48;
extern void* gptr_880af48[];
extern char sym_370200[];
extern "C" int sub_2634(int);
extern "C" void sub_2e68(int, void*);
extern "C" void sub_30dc(int, int);
extern "C" void sub_282c(int, int);
extern "C" void sub_3644(int, int, int);
extern "C" int sub_2b2c(int, int);
extern "C" void sub_351960(void*, int);
extern "C" int sub_991fc(int, void*);
extern "C" void sub_2654(int, int);
extern "C" int f_880af48(int a0)
{
int n = sub_2634(a0);
sub_2e68(a0, &gp_sym1_880af48);
sub_30dc(a0, -10001);
int i = 1;
while (i <= n) {
    sub_282c(a0, -1);
    sub_282c(a0, i);
    sub_3644(a0, 1, 1);
    int t = sub_2b2c(a0, -1);
    if (t == 0) return sub_991fc(a0, sym_370200);
    if (i >= 2) sub_351960(&gp_sym2_880af48, ((int*)gptr_880af48[0])[2]);
    sub_351960((void*)t, ((int*)gptr_880af48[0])[2]);
    sub_2654(a0, -2);
    i++;
}
sub_351960(&gp_sym3_880af48, ((int*)gptr_880af48[0])[2]);
return 0;
}
