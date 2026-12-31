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
extern "C" int checkReady(S*);
extern "C" void fn088e1a20(S* s, void** out)
{
    if (checkReady(s) > 0) {
        char* base = reinterpret_cast<char*>(s);
        *out = base + (static_cast<Word>(*s->p16416) * 8192) + 16;
    } else {
        *out = 0;
    }
}
