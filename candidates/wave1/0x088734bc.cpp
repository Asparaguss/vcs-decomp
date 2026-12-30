struct Node { Node* next; };
extern "C" void sub_088819ee8(void*);
static inline __attribute__((section(".data"))) signed char ext_088734bc(char x) { return (signed char)x; }
extern "C" void sub_088734bc(char* self, char idx)
{
    signed char c = ext_088734bc(idx);
    Node* n = c == -1 ? 0 : (Node*)(self + 52 * c + 4);
    sub_088819ee8(n);
    n->next = *(Node**)self;
    *(Node**)self = n;
}
