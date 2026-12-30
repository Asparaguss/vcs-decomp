typedef unsigned char Byte;
struct Heap { Byte pad[64]; };
struct S {
    Byte pad[12];
    void* ptr;
};
extern "C" {
extern Heap mainHeap;
void detachThing(void**, int);
void freeThing(Heap*, void*);
void fn088df968(S* s)
{
    if (s->ptr) {
        detachThing(&s->ptr, 2);
        freeThing(&mainHeap, s->ptr);
        s->ptr = 0;
    }
}
}
