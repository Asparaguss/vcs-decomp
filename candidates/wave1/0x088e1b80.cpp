struct Big {
    unsigned char pad[16432];
    void* field;
};
extern "C" void callTarget_088e1b80(void*, int);
extern "C" void wrap_088e1b80(Big* self) {
    callTarget_088e1b80(self->field, 1);
}
