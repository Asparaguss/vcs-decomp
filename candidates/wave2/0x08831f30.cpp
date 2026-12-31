typedef unsigned char Byte;
struct E_8831f30 { unsigned char b[48]; };
struct Callback_8831f30 { short adjust; short pad; int (*fn)(void*, int); };
struct Obj_8831f30 { unsigned char pad[304]; Callback_8831f30 cb; };
struct S_8831f30 {
    unsigned char pad0[92];
    Obj_8831f30* obj;
    unsigned char pad1[563-96];
    volatile unsigned char flags563;
    unsigned char pad2[976-564];
    E_8831f30 arr[1];
};
extern "C" int sub_1fc0c4(E_8831f30*);
extern "C" int f_8831f30(S_8831f30* self, int idx) {
    Callback_8831f30* cb;
    if (sub_1fc0c4(&self->arr[idx]) || (cb = (Callback_8831f30*)((char*)self->obj + 304), cb->fn((void*)((char*)self + cb->adjust), idx))) { return 1; } else {
        int mask = 0;
        switch (idx) {
        case 2: mask = 1; break;
        case 4: mask = 2; break;
        case 3: mask = 4; break;
        case 5: mask = 8; break;
        }
        if (self->flags563 & mask) return 0;
        return 1;
    }
}
