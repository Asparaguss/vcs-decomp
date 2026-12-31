typedef unsigned U;
struct T { char pad[16]; void* f16; };
extern "C" void* fn_0889a534(void*,U);
extern "C" void fn_08881498(void*);
void callMethodA(T* self,U* arg){
    fn_08881498(fn_0889a534(self->f16,arg[1]));
}
