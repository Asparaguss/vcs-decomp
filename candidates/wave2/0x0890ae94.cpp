typedef unsigned char Byte;
struct Obj { Byte pad0[92]; void* field92; };
struct Dispatch { short off; short pad; void (*fn)(void*, int); };
extern "C" void fn_0890be50(Obj*, int);
extern "C" void fn_0890ae94(Obj* self)
{
    fn_0890be50(self, 1);
    Dispatch* d = (Dispatch*)((char*)self->field92 + 248);
    d->fn((char*)self + d->off, 0);
}
