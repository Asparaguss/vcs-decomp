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
extern "C" Word resetA, resetB;
extern "C" int releaseSomething(void*, int);
extern "C" int fn088e1994(S* s)
{
    resetA = 0;
    resetB = 0;
    releaseSomething(s->p16432, 1);
    *s->p4 = 0;
    *s->p16416 = 0;
    *s->p16420 = 0;
    *s->p16424 = 0;
    return 0;
}
