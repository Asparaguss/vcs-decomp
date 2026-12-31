// US VCS candidate. Provisional name.
typedef unsigned char Byte;
struct S_8831790 {
    unsigned char pad0[96];
    int f96;
    unsigned char pad1[944 - 100];
    unsigned char state[4];
    unsigned char pad2[1264 - 948];
    void* arr[1];
};
extern "C" char g_8831790;
extern "C" int sub_3098d4(void*, int);
extern "C" void sub_201f80(void*, int, int, float, float);
extern "C" void sub_2fc014(S_8831790*, void*, int);
extern "C" void sub_41928(S_8831790*, int, int);
extern "C" void sub_265bc(S_8831790*, int);
extern "C" void f_8831790(S_8831790* self, int idx, int a2, int a3) {
    int flag = a3 & 0xff;
    int v = sub_3098d4(self->state, a2) & 0xff;
    void* elem = self->arr[idx];
    if (!elem) return;
    if (v == 1) {
        if (a2 == 4) {
            sub_201f80(&g_8831790, self->f96, 12, 0.0f, 1.0f);
            elem = self->arr[idx];
        }
        sub_2fc014(self, elem, 2);
    } else if (v == 3) {
        if (!flag) {
            sub_41928(self, idx, 5);
            elem = self->arr[idx];
        } else if (a2 == 4) {
            sub_265bc(self, 0);
            elem = self->arr[idx];
        }
        sub_2fc014(self, elem, 0);
    }
}
