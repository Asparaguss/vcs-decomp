typedef unsigned char Byte;
typedef unsigned short Half;
typedef unsigned Word;
struct S {
    Word f0, f4, f8, f12;
    Byte b16, b17, b18, b19;
    Word f20;
    short h24, h26, h28, h30, h32;
    void* table;
};
extern "C" char displayTable[];
extern "C" S* fn088df69c(S* s, int mode)
{
    s->table = displayTable;
    s->f12 = 0;
    s->b16 = mode;
    s->b17 = 0;
    s->b18 = 0;
    s->b19 = 0;
    s->f20 = 0;
    s->h24 = -1;
    s->h26 = -1;
    s->h28 = 0;
    s->h30 = -1;
    s->h32 = -1;
    s->f8 = 0;
    s->f0 = 0;
    s->f4 = 0;
    return s;
}
