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
extern "C" int releaseSomething(void*);
extern "C" int fn088e19ec(S* s)
{
    releaseSomething(s->field0);
    releaseSomething(s->p16432);
    return 0;
}
