typedef unsigned char Byte;
struct S {
    Byte pad[18];
    Byte flag;
    Byte pad2;
    void* ptr;
};
extern "C" void releaseThing(void*, int);
extern "C" void fn088df90c(S* s)
{
    if (s->ptr && s->flag) releaseThing(s->ptr, 3);
    s->ptr = 0;
}
