typedef unsigned U;
typedef unsigned char Byte;
struct Obj { Byte pad[33]; Byte f33; Byte pad2[22]; U f56; };
extern U g_lock;
extern U g_16e8;
extern "C" void call_02aafc8();
extern "C" int call_02aaca4(void*);
extern "C" int call_02aabc8(void*);
extern "C" U call_0150de8(U);
extern "C" void call_0361b0c();
extern "C" void call_013281c(U, U, U, U);
extern "C" void call_02ab460(U, U);
extern "C" void call_02ab008(U);
extern "C" void call_02aafe8();
U f(Obj* self){
    if(self->f33) return 1;
    call_02aafc8();
    int r = 0;
    r = call_02aaca4(&g_lock);
    if(r == -1) r = call_02aabc8(&g_lock);
    if(!g_16e8) call_0361b0c();
    U h = call_0150de8(g_16e8);
    call_013281c(h, self->f56, 0x100000, 0);
    call_02ab460(h, r);
    self->f33 = 1;
    call_02ab008(r);
    call_02aafe8();
    return 1;
}
