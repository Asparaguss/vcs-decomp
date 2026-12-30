typedef unsigned U;
typedef unsigned char Byte;
struct Obj { Byte pad[41]; Byte f41; };
extern "C" U call_187428(U);
extern "C" U call_188078(U);
extern "C" void call_1872c4(U);
extern "C" void call_029fd0(Obj*, U);
extern "C" void call_029c20(Obj*);
void f_0882da4c(Obj* self){
    if(self->f41) return;
    if(call_188078(call_187428(0))){
        call_1872c4(call_187428(0) + 2);
        call_1872c4(call_187428(0) + 52);
    }
    call_029fd0(self, 0);
    call_029c20(self);
}
