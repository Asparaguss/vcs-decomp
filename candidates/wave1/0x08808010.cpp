typedef unsigned U;
typedef unsigned char Byte;
typedef unsigned short Half;
struct ScriptThread {
    U prefix[4];
    U cursor;
    Byte pad[0x206-20];
    Half remaining;
    Byte unused;
    Byte accepted;
    Byte reserved[2];
    Byte inverted;
};
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
U* resolveHandle_08b65c68(ObjectPool*,int);
extern ObjectPool* objectPool_08badef8;
extern int scriptParameters_08bc7408[32];
}
template<class T> inline void combineTest(T* t,bool ok){
    bool result=ok!=bool(t->inverted);
    if(!t->remaining)t->accepted=result;
    else if(t->remaining--<=8)t->accepted=result&bool(t->accepted);
    else{
        t->accepted=result|bool(t->accepted);
        if(t->remaining<21)t->remaining=0;
    }
}
extern "C" int updateFlag_08808010(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    int ok; if(item[115]&0x100) goto T; ok=0; goto E; T: ok=1; E: combineTest(t,ok); return 0;
}
