struct Row_0884cf04 { signed char flags; char pad[23]; };
struct Data_0884cf04 { char pad0[12]; float a; char pad1[24]; float b; };
struct Outer_0884cf04 { char pad0[24]; Data_0884cf04* data; };
struct Holder_0884cf04 { char pad[4]; Outer_0884cf04* items[2]; };
struct Global_0884cf04 { char pad[12]; int field; };
extern "C" {
extern Global_0884cf04* global_0884d2ec;
int call_184080(void*);
void call_1840d8(void*,float);
void func_0884cf04(Row_0884cf04* rows, Holder_0884cf04* holder, int count){
    Outer_0884cf04** p=holder->items;
    for(;*p;++p){
        Data_0884cf04* d=(*p)->data;
        for(int i=0;i<count;++i){
            if((rows[i].flags & 8) && global_0884d2ec->field) continue;
            void* seg=(char*)*p + i*32;
            if(call_184080(seg)) call_1840d8(seg,d->b-d->a);
        }
    }
}
}
