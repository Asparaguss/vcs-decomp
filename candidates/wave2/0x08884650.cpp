typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
void writeScriptArguments_08862890(ScriptThread*,U*,int);
U* resolveHandle_08b65c68(void*,int);
extern int scriptParameters_08bc7408[32];
extern void* objectPool_08badef8;
}
extern "C" int handler_08884650(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* rec=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    scriptParameters_08bc7408[0]=*(U*)((Byte*)rec+776);
    writeScriptArguments_08862890(t,&t->cursor,1);
    return 0;
}
