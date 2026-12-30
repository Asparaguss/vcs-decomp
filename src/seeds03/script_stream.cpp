// US VCS script handlers. Layout and service names are provisional.
// Collector advances the cursor before subsequent reads of the argument array.
typedef unsigned U;
typedef unsigned char Byte;
struct ScriptThread { U prefix[4]; U cursor; };
struct ObjectPool;
extern "C" {
void collectParameters_0886589c(ScriptThread*,U*,int,int*);
extern ObjectPool* objectPool_08badef8;
extern ObjectPool* objectPool_08badefc;
extern ObjectPool* objectPool_08badf08;
U* resolveHandle_08b65c68(ObjectPool*,int);
U* resolveHandle_08b65cc4(ObjectPool*,int);
U* resolveHandle_08b65d28(ObjectPool*,int);
extern int scriptParameters_08bc7408[32];

int setObjectWord_08b2bed8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    target[444]=scriptParameters_08bc7408[1];
    return 0;
}

int toggleWordFlag_08a1288c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65d28(objectPool_08badf08,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[18]|=512;
    }else{
        int clearMask=~512;
        target[18]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae6a38(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[1060]|=4;
    }else{
        int clearMask=~4;
        target[1060]&=clearMask;
    }
    return 0;
}
}
