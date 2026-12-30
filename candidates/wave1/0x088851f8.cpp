typedef unsigned U;
struct T { char pad[16]; void* f16; };
extern "C" void* fn_0889a4d4(void*,U);
extern "C" void fn_08881498(void*);
void callMethodB(T* self,U* arg){
    fn_08881498(fn_0889a4d4(self->f16,arg[1]));
}
