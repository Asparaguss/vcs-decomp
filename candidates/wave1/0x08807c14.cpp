extern "C" void returnToPool_08807cb8(void*);
struct Node { int unused; Node* previous; Node* next; };
struct List { Node* head; };
extern "C" void dispose_08807c14(List* list){
    Node* node = list->head;
    while(node){
        Node* current = node;
        node = node->next;
        if(list->head == current) list->head = current->next;
        if(current->previous) current->previous->next = current->next;
        if(current->next) current->next->previous = current->previous;
        if(current) returnToPool_08807cb8(current);
    }
}
