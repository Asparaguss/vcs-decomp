struct Node {
    Node* next;
    void* obj;
};
struct Big {
    char pad0[260];
    Node* head;
    int count;
};
extern "C" void func_1580c(void*, Node*);
extern "C" void f_88189b4(char* base, int idx) {
    Big* e = (Big*)(base + idx * 28);
    Node* node = e->head;
    while (node) {
        Node* next = node->next;
        func_1580c(base, node);
        node = next;
    }
    e->head = 0;
    e->count = 0;
}
