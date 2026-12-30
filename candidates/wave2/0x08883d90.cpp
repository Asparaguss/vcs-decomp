typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65cc4(void*,int);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badefc;
}
extern "C" int setByteFlag_08883d90(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    target[1654]|=2;
    return 0;
}
