struct Node { Node* next; char pad0[4]; Node* prev; };
struct S_887f10c { Node* p; };
extern "C" void fn_31d2b4(Node*);
extern "C" S_887f10c* f_887f10c(S_887f10c* self) {
    Node* n = self->p;
    if (n->next) {
        n->next->prev = n;
        fn_31d2b4(n->next);
    }
    return self;
}
