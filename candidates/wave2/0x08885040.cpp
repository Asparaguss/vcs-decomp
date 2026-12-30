typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(void*,int);
U* callback_0104c10(void*,U,U);
void callback_008c474(void*,float);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badef8;
}
extern "C" int handler_08885040(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    U* rec=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U a=scriptParameters_08bc7408[1];
    float f=*(float*)&scriptParameters_08bc7408[2];
    U* out=callback_0104c10(rec,*(U*)((Byte*)rec+80),a);
    if(out) callback_008c474(out,f);
    return 0;
}
