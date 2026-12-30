typedef unsigned char Byte;
typedef unsigned Word;
struct S {
    Word f0, f4, f8, f12;
    Byte b16, b17, b18, b19;
    Word f20;
    short h24, h26, h28, h30, h32;
    void* table;
};
extern "C" char displayTable[];
extern "C" void disposeDisplay(S*);
extern "C" void fn088df6ec(S* s, Word flags)
{
    if (s) {
        s->table = displayTable;
        if (flags & 1) disposeDisplay(s);
    }
}
