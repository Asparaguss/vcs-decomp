extern "C" void callTarget_088e1cec(int, int, int, void*);
struct Layout_088e1cec {
    char pad[16420];
    void* pointer16420;
    char padmid[4];
    void* pointer16428;
};
extern "C" int state_088e1cec(Layout_088e1cec* self) {
    int index = *reinterpret_cast<int*>(self->pointer16420);
    void* target = reinterpret_cast<char*>(self) + index * 0x2000 + 16;
    callTarget_088e1cec(0, 0x8000, 0x8000, target);
    int* counter = reinterpret_cast<int*>(self->pointer16420);
    int modulus = *reinterpret_cast<int*>(self->pointer16428);
    *counter = (*counter + 1) % modulus;
    return 0;
}
