struct Node {
    unsigned pad;
    int* field;
};
extern "C" int readNode_088e1b74(Node* self) {
    return *self->field;
}
