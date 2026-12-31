typedef unsigned U;
extern "C" void initializeBase_08a7fb50(void*);
extern "C" void* reserveObject_08abe278(U);
extern "C" void* construct_08826b7c(void*,void*);
extern const U vtable_08ba4c50[];

extern "C" void* initialize_08825e1c(void* self){
    initializeBase_08a7fb50(self);
    reinterpret_cast<const U**>(self)[27]=vtable_08ba4c50;
    for(int i=0;i<4;i++) reinterpret_cast<float*>(self)[54+i]=0.0f;
    void* owned=0;
    void* memory=reserveObject_08abe278(0x180);
    if(memory){
        construct_08826b7c(memory,self);
        owned=memory;
    }
    reinterpret_cast<void**>(self)[28]=owned;
    return self;
}
