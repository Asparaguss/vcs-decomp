typedef unsigned U;
struct S { U pad[111]; U f444; U f448; };
void clearCounters_0882bbd0(S* self){
    self->f448 = 0;
    self->f444 = 0;
}
