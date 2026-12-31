typedef unsigned char Byte;
struct S_8831b44 {
    unsigned char pad0[944];
    unsigned char state[32];
    float f976;
    unsigned char pad2[1336-980];
    void* ptr1336;
};
extern "C" int sub_309940(void*, int);
extern "C" float sub_1fc044(void*);
extern "C" int sub_41928(S_8831b44*, int, int);
extern "C" void sub_2fc014(S_8831b44*, void*, int);
extern "C" void sub_309904(void*, int, int);
extern "C" int f_8831b44(S_8831b44* self) {
    if (sub_309940(&self->state[0], 0) == 2) {
        if (self->f976 > sub_1fc044(&self->f976) * 0.4f) {
            int r = sub_41928(self, 0x12, 2);
            sub_2fc014(self, self->ptr1336, 0);
            sub_309904(&self->state[0], 0, 3);
            return r;
        }
    }
    return 0;
}
