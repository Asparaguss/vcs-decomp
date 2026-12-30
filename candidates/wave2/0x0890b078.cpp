typedef unsigned char Byte;
typedef short S16;
struct Obj {
    Byte pad0[0x388];
    S16 s388;
    S16 s38a;
    Byte pad1[0x790 - 0x38c];
    Byte b790;
};
extern "C" void fn_0890905c(Obj*);
extern "C" void fn_0890b078(Obj* self)
{
    fn_0890905c(self);
    self->s38a = 0;
    self->s388 = 0;
    self->b790 = 0;
}
