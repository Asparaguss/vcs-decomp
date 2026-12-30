typedef unsigned char Byte;
struct Obj { Byte pad0[2240]; int f2240; };
extern "C" void fn_0890d7c0(Obj*);
extern "C" void fn_08929ee4(Obj*);
extern "C" void fn_0890cc6c(void* unused, Obj* self)
{
    self->f2240 = 0;
    fn_0890d7c0(self);
    fn_08929ee4(self);
}
