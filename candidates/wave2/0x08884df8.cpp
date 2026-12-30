typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(void*,int);
U* callback_01049b8(void*,U,U,U);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badef8;
}
extern "C" int handler_08884df8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    U* rec=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U a=scriptParameters_08bc7408[1];
    U b=scriptParameters_08bc7408[2];
    U f=*(U*)((Byte*)rec+80);
    U* out=callback_01049b8(rec,f,a,b);
    out[2]|=0x40000;
    return 0;
}
