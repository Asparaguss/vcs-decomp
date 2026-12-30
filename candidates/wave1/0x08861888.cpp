struct Thunk {
    void* unknown0;
    void* unknown1;
    void (*call)(void*);
};

extern "C" void func_8861888(Thunk* self, void* argument)
{
    self->call(argument);
}
