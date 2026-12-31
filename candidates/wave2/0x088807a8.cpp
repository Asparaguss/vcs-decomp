typedef unsigned U;
typedef unsigned char Byte;
struct SlotB { Byte pad[12]; Byte flag; Byte rest[35]; };
extern "C" {
void callback_08881dfc(SlotB*,U,U);
extern U dataA[];
extern SlotB dataB[];
}
extern "C" void helper_088807a8(){
    int i; U* a; SlotB* b;
    i=0; a=dataA; b=dataB+i;
    for(i=0;i<32;i++){
        U v=*a;
        SlotB* p=b;
        Byte f=p->flag;
        if(f) callback_08881dfc(p,v,0);
        a++;
        b++;
    }
}
