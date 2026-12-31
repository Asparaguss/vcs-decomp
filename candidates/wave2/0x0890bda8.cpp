typedef unsigned int U;
typedef unsigned char Byte;
struct Node { Node* next; U pad4; U flags; };
struct Obj { Byte pad0[0x50]; Node* field80; };
extern "C" Node* func_0884d5d4(Node*);
extern "C" void fn_0890bda8(Obj* self)
{
    Node* node = func_0884d5d4(self->field80);
    while (node) {
        if (!((Byte)((node->flags & 0x10u) != 0)))
            node->flags &= ~1u;
        node = node->next;
    }
}
