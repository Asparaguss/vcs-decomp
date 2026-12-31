typedef unsigned U;
typedef unsigned char Byte;
struct Obj {
    Byte pad0[76];
    U f76;
    Byte pad1[390];
    short h470;
    Byte pad2[4];
    Byte f476;
    Byte pad3[5];
    signed char b482;
};
extern int g_limit;
extern U* g_arr;
extern "C" void call_029dba4(void*, void*, void*);
extern "C" void call_02cc934(Obj*);
void f_0882ba58(Obj* self){
    if(self->f76 & 0x40) return;
    short h = self->h470;
    if(h != -1 && self->f476 == 3 && ((self->b482 & 0x80) ? true : false)) {
        void* p = 0;
        if(h < g_limit) p = (void*)g_arr[h];
        call_029dba4(p, (void*)((Byte*)self + 432), (void*)((Byte*)self + 436));
    }
    call_02cc934(self);
}
