typedef unsigned U;
struct Base { U f0; U f4; U f8; U f12; U f16; };
extern const U vtable_08ba5414[];
extern U object_gp_088bb6c0;
Base* initBaseC(Base* self){
    self->f4=(U)vtable_08ba5414;
    self->f8=0;
    self->f12=(U)&object_gp_088bb6c0;
    self->f16=0;
    return self;
}
