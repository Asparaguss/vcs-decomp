typedef unsigned U;
typedef unsigned char Byte;
struct Slot { Byte data[48]; };
extern "C" {
void callback_08881dfc(Slot*,U,U);
extern U dataA[];
extern Slot dataB[];
}
extern "C" void helper_088805f0(U index,U value){
    Byte v=value;
    U i=index;
    callback_08881dfc(&dataB[i],dataA[i],v);
    dataA[i]=0;
}
