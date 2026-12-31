struct Node {
    unsigned pad;
    int* field;
};
extern "C" int setNodeOne_088e1b60(Node* self) {
    *self->field = 1;
    return 0;
}
