typedef unsigned Word;
struct S { Word f0, f4; void* data; };
extern "C" void* createDisplayData(void*);
extern "C" void fn088df720(S* s, void* arg)
{
    s->data = createDisplayData(arg);
}
