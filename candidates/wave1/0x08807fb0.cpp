typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
void clearTarget_08ac7c60(U*);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}

extern "C" int assignAction_08807fb0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    actor[115]&=~256u;
    clearTarget_08ac7c60(actor);
    actor[160]=0;
    return 0;
}
