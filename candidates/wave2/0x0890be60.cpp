typedef unsigned char Byte;
struct Obj { Byte pad0[0x50]; void* field80; };
extern "C" int copyPair_08908c10(Obj*, void*, int);
extern "C" int fn_0890be60(Obj* self)
{
    int r = copyPair_08908c10(self, self->field80, 2);
    if (!r) r = copyPair_08908c10(self, self->field80, 3);
    if (!r) r = copyPair_08908c10(self, self->field80, 4);
    if (!r) r = copyPair_08908c10(self, self->field80, 5);
    return r;
}
