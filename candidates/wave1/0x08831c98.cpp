// US VCS candidate. Provisional name.
struct S_8831c98 { unsigned char pad[1264]; int arr[1]; };
extern "C" int f_8831c98(S_8831c98* a0, int i) {
    if (a0->arr[i] == 0) return 0;
    return 1;
}
