typedef unsigned U;
struct Entry { char pad0[4]; int type; char pad1[8]; int value; char pad2[4]; };
struct Obj { char pad0[0x90]; int count; char pad1[8]; unsigned char flag; void* table; };
struct Local { int a,b,c,d; };
extern "C" {
extern char data_001df80[];
extern void* service_gp;
void f_2bb2d8(const char*);
void f_15c154(Local*);
void f_976ac(Local*,int,float);
void f_59b0();
void f_361844();
void f_aa7c(void*);
void* f_15c424();
void f_e0294(void*,int,float);
void f_10449c(void*);
void func_0884c9c8(Obj* self){
    if(self->flag) return;
    f_2bb2d8(data_001df80);
    Local local;
    f_15c154(&local);
    f_976ac(&local,1,4000.0f);
    f_59b0();
    if(!service_gp) f_361844();
    f_aa7c(service_gp);
    char* p = (char*)f_15c424();
    f_e0294(p,0,-1000.0f);
    self->count = 0;
    for(int i=0;i<10;i++){
        if(*(volatile int*)(p + 1396 + i*28 + 4)){
            *(int*)((char*)self->table + 8796 + self->count*4) = *(int*)(p + 1396 + i*28 + 4);
            *(int*)((char*)self->table + 8836 + self->count*4) = *(int*)(p + 1396 + i*28 + 16);
            self->count++;
        }
    }
    f_10449c(p);
    self->flag = 1;
}
}
