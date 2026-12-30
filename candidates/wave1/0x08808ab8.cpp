typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
void assignAction_08acd4bc(U*,int);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
extern "C" int assignAction_08808ab8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    actor[115]&=~256u;
    assignAction_08acd4bc(actor,0x23);
    return 0;
}
