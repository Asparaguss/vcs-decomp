typedef unsigned Word;
struct S {
    void* field0;
    Word* p4;
    char pad1[8];
    char blocks[16384];
    Word arr[4];
    int* p16416;
    Word* p16420;
    int* p16424;
    int* p16428;
    void* p16432;
    unsigned char flag;
};
extern "C" int beginThing(void*, int, int);
extern "C" int endThing(void*, int);
extern "C" int fn088e1acc(S* s)
{
    beginThing(s->field0, 1, 0);
    ++*s->p16424;
    endThing(s->field0, 1);
    *s->p16416 = (*s->p16416 + 1) % *s->p16428;
    return 0;
}
