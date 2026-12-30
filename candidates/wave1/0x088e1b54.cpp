struct Big {
    unsigned char pad[16424];
    int* field;
};
extern "C" int readNode_088e1b54(Big* self) {
    return *self->field;
}
