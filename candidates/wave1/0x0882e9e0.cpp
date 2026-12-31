typedef unsigned char Byte;
struct Obj { Byte pad[42]; Byte flag; Byte state; };
extern "C" void requestReset(Obj*, int);
extern "C" void clearState_0882e9e0(Obj* self){
    if(self->flag) requestReset(self, 2);
    self->state = 0;
}
