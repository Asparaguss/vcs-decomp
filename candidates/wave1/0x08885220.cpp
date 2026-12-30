typedef unsigned U;
struct T { char pad[16]; void* f16; };
extern "C" void fn_0880282c(void*,int);
extern "C" void fn_0889980c(void*,U,U,U);
extern "C" void fn_08802654(void*,int);
void buildA(T* self,U p1,U p2){
    fn_0880282c(self->f16,-10001);
    fn_0889980c(self->f16,p2,p1,0);
    fn_08802654(self->f16,-2);
}
