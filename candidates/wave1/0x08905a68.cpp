typedef int Vec4 __attribute__((mode(V4SF)));
struct Node;
extern "C" void prepareNode_08905a68(Node*);
extern "C" void placeNode_08905a68(Node*, float, float, float);
extern "C" void refreshNode_08905a68(Node* self)
{
    Vec4* src = (Vec4*)((char*)self + 48);
    float saved[4];
    *(Vec4*)saved = *src;
    prepareNode_08905a68(self);
    placeNode_08905a68(self, saved[0], saved[1], saved[2]);
}
