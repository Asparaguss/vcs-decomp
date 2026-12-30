typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(void*,int);
U* callback_0104c10(void*,U,U);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badef8;
}
extern "C" int handler_08884f08(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,3,scriptParameters_08bc7408);
    U* rec=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    U a=scriptParameters_08bc7408[1];
    float f=*(float*)&scriptParameters_08bc7408[2];
    U* out=callback_0104c10(rec,*(U*)((Byte*)rec+80),a);
    if(out){
        *(float*)((Byte*)out+36)=f;
        out[2]|=4;
        out[2]|=8;
    }
    return 0;
}
