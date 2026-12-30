typedef unsigned char Byte;
struct E_8832024 { unsigned char b[48]; };
struct Callback_8832024 { short adjust; short pad; int (*fn)(void*, int); };
struct Obj_8832024 { unsigned char pad[304]; Callback_8832024 cb; };
struct S_8832024 {
    unsigned char pad0[92];
    Obj_8832024* obj;
    unsigned char pad1[976-96];
    E_8832024 arr[1];
};
extern "C" int sub_1fc104(void*);
extern "C" int f_8832024(S_8832024* self, int idx) {
    Callback_8832024* cb;
    if (sub_1fc104(&self->arr[idx]) ||
        (cb = (Callback_8832024*)((char*)self->obj + 304),
         cb->fn((void*)((char*)self + cb->adjust), idx)))
        return 1;
    return 0;
}
