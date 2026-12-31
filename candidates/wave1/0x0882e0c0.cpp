typedef unsigned U;
struct Obj { U f0; U* f4; U* f8; U pad; U* f16; U* f20; };
extern "C" void call_02de540(U);
void f_0882e0c0(Obj* self){
    call_02de540(self->f0);
    for(U i=0; i < (U)(self->f20 - self->f16); ++i) call_02de540(self->f16[i]);
    for(U i=0; i < (U)(self->f8 - self->f4); ++i) call_02de540(self->f4[i]);
}
