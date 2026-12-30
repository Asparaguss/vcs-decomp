typedef unsigned char Byte;
typedef unsigned short Half;
typedef int Quad __attribute__((mode(V4SF)));
struct Rec_0884c57c;
extern "C" {
extern Byte g_disable;
extern char g_pool_desc[64];
extern char g_list;
int sub_0001b316c(void*, Byte, void*, int);
void sub_0001b322c(void*, Byte, void*, int);
void sub_00202228(void*, void*);
}
struct Rec_0884c57c {
    Half kind;
    Byte pad2[14];
    Quad q;
    int w32;
    int w36;
    Rec_0884c57c();
};
void* operator new(unsigned);
extern "C" void func_0884c57c(Byte kind, void* src, int arg){
    if(g_disable)return;
    if(arg){
        if(sub_0001b316c(g_pool_desc,kind,src,arg)!=0)return;
    }
    Rec_0884c57c* p=new Rec_0884c57c;
    if(!p)return;
    Quad val=*reinterpret_cast<Quad*>(src);
    Quad* dst=&p->q;
    *reinterpret_cast<volatile Quad*>(dst)=val;
    p->kind=(Byte)kind;
    p->w36=arg;
    p->w32=-5;
    sub_0001b322c(g_pool_desc,kind,src,arg);
    sub_00202228(&g_list,p);
}
