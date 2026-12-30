typedef unsigned char Byte;
struct S_88321ac {
    unsigned char pad[1264];
    void* arr[1];
};
extern char g_88321ac[16];
extern "C" void sub_41928(S_88321ac*, int, int);
extern "C" void sub_16ee68(void*, void*, void**);
extern "C" void f_88321ac(S_88321ac* self, int idx) {
    sub_41928(self, idx, 1);
    void* out = 0;
    sub_16ee68(self->arr[idx], &g_88321ac, &out);
    if (out) ((unsigned char*)out)[2] = 0;
}
