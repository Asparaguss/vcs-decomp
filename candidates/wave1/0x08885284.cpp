typedef unsigned U;
struct T { char pad[16]; void* f16; };
extern "C" void fn_0889928c(void*,U);
extern "C" void fn_08802de0(void*,const char*,int);
extern "C" void fn_0880282c(void*,int);
extern "C" void fn_08803414(void*,int);
extern "C" void fn_0889980c(void*,U,U,U);
extern "C" void fn_08802654(void*,int);
extern char marker_088bb9cc[7];
void buildB(T* self,U p1,U p2){
    fn_0889928c(self->f16,p2);
    fn_08802de0(self->f16,marker_088bb9cc,7);
    fn_0880282c(self->f16,-2);
    fn_08803414(self->f16,-3);
    fn_0889980c(self->f16,0,p1,0);
    fn_08802654(self->f16,-2);
}
