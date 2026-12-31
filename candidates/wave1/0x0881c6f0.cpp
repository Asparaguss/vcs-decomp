extern "C" void func_2a980c(void*);

extern "C" char global_seed[256];

struct Thing {
    char pad0[92];
    void* field5c;
    char pad1[380 - 96];
    int field17c;
    float field180;
};

extern "C" void* f_0881c6f0(Thing* self)
{
    func_2a980c(self);
    self->field5c = global_seed + 0x3a08f0;
    self->field180 = 0.0f;
    self->field17c = 5;
    return self;
}
