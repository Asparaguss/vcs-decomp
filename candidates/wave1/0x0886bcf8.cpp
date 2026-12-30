typedef unsigned U;
struct Arena;
extern "C" {
void* allocateFrom_08abe57c(Arena*,U);
extern Arena arena_08bc8e40;
void init_088676f0(void*,void*);
extern const U vtable_08ba53b4[];
void* createInArena_0886bcf8(void* unused,void* arg){
    void* result=0;
    void* object=allocateFrom_08abe57c(&arena_08bc8e40,0x220);
    if(object){
        init_088676f0(object,arg);
        static_cast<const U**>(object)[1]=vtable_08ba53b4;
        result=object;
    }
    return result;
}
}
