typedef unsigned U;
extern "C" void call_036f44c(U, U);
extern "C" U call_0231bc();
extern "C" U call_0231c8(U);
void init_088271e0(){
    call_036f44c(0, 0x4000);
    call_0231c8(call_0231bc() & 0xfffff07f);
}
