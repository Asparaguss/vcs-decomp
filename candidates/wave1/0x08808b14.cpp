typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
void assignTask_08acd698(U*,int,U*);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
extern "C" int assignTask_08808b14(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    actor[115]&=~256u;
    U* target=reinterpret_cast<U*>(actor[288]);
    assignTask_08acd698(actor,0x10,target);
    return 0;
}
