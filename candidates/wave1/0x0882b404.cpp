typedef unsigned U;
struct S { U pad[18]; U f72; U pad2[38]; U f228; };
extern "C" U call_02745c(S*);
U isReady_0882b404(S* self){
    if(!call_02745c(self)) return 0;
    if(!(self->f72 & 0x00800000u)) return self->f228 != 0;
    return 1;
}
