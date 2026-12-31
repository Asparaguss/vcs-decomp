typedef unsigned char Byte;
struct S_88316cc {
    unsigned char pad0[944];
    unsigned char state[4];
    unsigned char pad1[1264-948];
    void* arr[1];
};
extern "C" int sub_3098d4(void*, int);
extern "C" void sub_2fc014(S_88316cc*, void*, int);
extern "C" void sub_41928(S_88316cc*, int, int);
extern "C" void f_88316cc(S_88316cc* self, int idx, int a2, int a3) {
    int flag = a3 & 0xff;
    int v = sub_3098d4(self->state, a2) & 0xff;
    void* elem = self->arr[idx];
    if (!elem) return;
    if (v == 1) {
        sub_2fc014(self, elem, 2);
    } else if (v == 3) {
        if (!flag) {
            sub_41928(self, idx, 0);
            elem = self->arr[idx];
        }
        sub_2fc014(self, elem, 0);
    }
}
