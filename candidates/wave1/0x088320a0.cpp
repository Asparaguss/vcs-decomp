// US VCS candidate. Provisional name.
struct E_88320a0 { unsigned char b[48]; };
struct S_88320a0 { unsigned char pad[976]; E_88320a0 arr[1]; };
extern "C" int sub_1fc0c4(void*);
extern "C" int f_88320a0(S_88320a0* a0, int i) {
    if (sub_1fc0c4(&a0->arr[i])) return 1;
    return 0;
}
