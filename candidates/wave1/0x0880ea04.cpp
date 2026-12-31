struct Node { Node* next; Node* prev; int key; };
struct Self { char pre[6896]; Node* list; };
extern "C" int f(Self* self, int key)
{
    Node* head = self->list;
    Node* volatile a;
    Node* volatile c;
    Node* volatile b;
    Node* n = head->next;
    a = n;
    n = a;
    b = n;
    n = b;
    int cond = (unsigned char)(n != head);
    if ((a = head, cond)) {
        do {
        if (n->key == key) return 1;
        c = n;
        n = n->next;
        a = head;
        b = n;
        n = b;
        cond = (unsigned char)(n != head);
        } while (cond);
    }
    return 0;
}
