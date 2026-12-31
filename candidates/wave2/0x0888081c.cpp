typedef unsigned U;
typedef unsigned char Byte;
struct SlotB { Byte pad[12]; Byte flag; Byte rest[35]; };
extern "C" {
void callback_08881dfc(SlotB*,U,U);
extern U dataA[];
extern SlotB dataB[];
}
extern "C" U handler_0888081c(U id, Byte value){
    for(int i=0;i<32;i++){
        if(dataA[i]==id){
            callback_08881dfc(&dataB[i],dataA[i],value);
            dataA[i]=0;
            return 1;
        }
    }
    return 0;
}
