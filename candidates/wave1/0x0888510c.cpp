typedef unsigned U;
struct T { char pad[16]; void* f16; };
typedef void (*Fn)(void*);
struct Entry { void* pad0; Fn fn; };
extern "C" {
void* call_088675d4(T*);
void  fn_08802654(void*,int);
void  fn_08802e68(void*,const void*);
void  fn_08802fa8(void*,const void*,int);
void  fn_088033cc(void*,int);
extern Entry table_08b763c0[];
extern char gpstr_088bb9c0[4];
extern char blob_08801328[];
}
void observeA(T* self){
    void* h=call_088675d4(self);
    self->f16=h;
    void* arg=h;
    Entry* e=table_08b763c0;
    Fn fn=e->fn;
    if(fn==0)goto done;
    do{
        fn(arg);
        fn_08802654(self->f16,0);
        e++;
        fn=e->fn;
        arg=self->f16;
    }while(fn!=0);
done:
    fn_08802e68(arg,gpstr_088bb9c0);
    fn_08802fa8(self->f16,blob_08801328,0);
    fn_088033cc(self->f16,-10001);
}
