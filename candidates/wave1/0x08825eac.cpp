typedef unsigned U;
struct Arena;
extern "C" void initializeBase_08a7fb50(void*);
extern "C" void bind_08adef00(void*,void*,void*);
extern "C" void* reserveObject_08abe278(U);
extern "C" void construct_08826b7c(void*,void*);
extern "C" void forward_08825fb8(void*);
extern "C" void* allocateFrom_08abe57c(Arena*,U);
extern "C" void construct_08825844(void*,void*);
extern "C" void bind_08a9b9f4(void*,short,void*);
extern "C" void call_0888f9a4(void*);
extern const U vtable_08ba4c50[];
extern Arena arena_088230d0;
extern char global_08823250[64];

extern "C" void* initialize_08825eac(void* self,void* arg){
    initializeBase_08a7fb50(self);
    reinterpret_cast<const U**>(self)[27]=vtable_08ba4c50;
    for(int i=0;i<4;i++) reinterpret_cast<float*>(self)[54+i]=0.0f;
    bind_08adef00(global_08823250,self,arg);
    reinterpret_cast<void**>(self)[26]=arg;
    void* owned=0;
    void* memory=reserveObject_08abe278(0x180);
    if(memory){
        construct_08826b7c(memory,self);
        owned=memory;
    }
    reinterpret_cast<void**>(self)[28]=owned;
    forward_08825fb8(self);
    char pad[20];
    void* result=0;
    short model=reinterpret_cast<short*>(self)[5];
    void* item=allocateFrom_08abe57c(&arena_088230d0,0x230);
    if(item){
        construct_08825844(item,arg);
        result=item;
    }
    bind_08a9b9f4(self,model,result);
    call_0888f9a4(self);
    return self;
}
