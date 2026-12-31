typedef unsigned Word;
struct S {
    void* field0;
    Word* p4;
    char pad1[8];
    char blocks[16384];
    Word arr[4];
    Word* p16416;
    Word* p16420;
    Word* p16424;
    Word* p16428;
    void* p16432;
    unsigned char flag;
};
extern "C" {
struct SmallGlobal { char pad[8]; };
extern SmallGlobal initGlobal;
extern char peripheralRegion[];
extern Word gPtr4, gPtr16, gPtr20, gPtr24, gPtr28;
int extCheckA();
int extCheckB(Word, Word);
void* extCreate(void*, Word, Word, Word, Word);
int fn088e18b4(S* s, int unused, Word mode)
{
    int result = 0;
    if (!s->flag) {
        if (extCheckA()) result = -1;
        if (extCheckB(0, 0x800)) result = -1;
        s->flag = 1;
    }
    s->field0 = extCreate(&initGlobal, 0, 1, 1, 0);
    s->p16432 = extCreate(peripheralRegion, 0, 0, 1, 0);
    s->p4 = &gPtr4;
    s->p16416 = &gPtr16;
    s->p16420 = &gPtr20;
    s->p16424 = &gPtr24;
    s->p16428 = &gPtr28;
    *s->p16428 = mode;
    return result;
}
}
