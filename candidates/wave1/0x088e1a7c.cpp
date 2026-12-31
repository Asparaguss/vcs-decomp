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
extern "C" Word currentMotion;
extern "C" int fn088e1a7c(S* s, int value)
{
    int result = 0;
    if (value == -1) value = (int)((Word)currentMotion + 4180);
    currentMotion = (Word)value;
    s->arr[*s->p16416] = (Word)value;
    return result;
}
