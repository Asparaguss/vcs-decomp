typedef unsigned U;
struct Arena;
extern "C" void* allocateFrom_08abe57c(Arena*,U);
extern "C" void* construct_08825424(void*,void*);
extern const U vtable_08ba92b4[];
extern Arena arena_088230d0;

extern "C" void* create_08825d7c(U unused,void* source){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_088230d0,0x230);
    if(object){
        construct_08825424(object,source);
        reinterpret_cast<const U**>(object)[1]=vtable_08ba92b4;
        reinterpret_cast<float*>(object)[136]=reinterpret_cast<float*>(source)[136];
        reinterpret_cast<float*>(object)[137]=reinterpret_cast<float*>(source)[137];
        reinterpret_cast<float*>(object)[138]=reinterpret_cast<float*>(source)[138];
        result=object;
    }
    return result;
}
