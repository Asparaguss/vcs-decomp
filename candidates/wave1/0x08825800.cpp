typedef unsigned U;
extern "C" void initializeBase_08a7f694(void*);
extern const U vtable_08ba92b4[];

extern "C" void* initialize_08825800(void* self){
    initializeBase_08a7f694(self);
    reinterpret_cast<const U**>(self)[1]=vtable_08ba92b4;
    reinterpret_cast<float*>(self)[136]=0.0f;
    reinterpret_cast<float*>(self)[137]=0.0f;
    reinterpret_cast<float*>(self)[138]=0.0f;
    return self;
}
