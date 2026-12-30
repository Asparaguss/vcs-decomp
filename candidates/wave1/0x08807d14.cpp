typedef unsigned U;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
void leaf_0890b900(U*);
U randomWord();
void leaf_0890a728(U*,char);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
extern "C" int assignRandom_08807d14(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* actor=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    leaf_0890b900(actor);
    int idx=scriptParameters_08bc7408[1];
    char v;
    if(idx<0 || idx>=8) goto RAND;
    v=(char)idx;
    goto DONE;
RAND:
    v=(char)(((long long)randomWord()*7)>>31);
DONE:
    leaf_0890a728(actor,v);
    return 0;
}
