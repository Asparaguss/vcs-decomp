// US VCS candidate. Provisional name.
struct S_8832180 { unsigned char pad[1756]; int arr[4]; };
extern "C" void f_8832180(S_8832180* a0, int v) {
    for (int i = 0; i < 4; i++)
        if (a0->arr[i] == v) a0->arr[i] = 0;
}
