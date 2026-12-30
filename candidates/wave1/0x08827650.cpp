typedef unsigned U;
struct S { U pad[16]; U f64; U f68; U f72; };
S* resetFlags_08827650(S* self){
    self->f64 = 0;
    self->f72 &= 0xfffffffeu;
    return self;
}
