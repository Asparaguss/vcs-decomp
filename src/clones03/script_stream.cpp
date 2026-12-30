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

int setObjectWord_08b2ecbc(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    target[316]=scriptParameters_08bc7408[1];
    return 0;
}

int setObjectWord_08b2ed10(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    target[317]=scriptParameters_08bc7408[1];
    return 0;
}

int setObjectWord_08b2f1b8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    target[552]=scriptParameters_08bc7408[1];
    return 0;
}

int toggleWordFlag_08a12c10(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65d28(objectPool_08badf08,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[19]|=16;
    }else{
        int clearMask=~16;
        target[19]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b29d14(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[114]|=16384;
    }else{
        int clearMask=~16384;
        target[114]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b2af84(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[116]|=128;
    }else{
        int clearMask=~128;
        target[116]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b2d394(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[117]|=4;
    }else{
        int clearMask=~4;
        target[117]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b2d854(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[117]|=128;
    }else{
        int clearMask=~128;
        target[117]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b2d8c8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[117]|=256;
    }else{
        int clearMask=~256;
        target[117]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b2d93c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[117]|=512;
    }else{
        int clearMask=~512;
        target[117]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b30660(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[115]|=1;
    }else{
        int clearMask=~1;
        target[115]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b30e88(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[119]|=4;
    }else{
        int clearMask=~4;
        target[119]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b3103c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[119]|=32;
    }else{
        int clearMask=~32;
        target[119]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b310b0(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[119]|=16;
    }else{
        int clearMask=~16;
        target[119]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b311b8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[119]|=256;
    }else{
        int clearMask=~256;
        target[119]&=clearMask;
    }
    return 0;
}

int toggleWordFlag_08b3122c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* target=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        target[119]|=512;
    }else{
        int clearMask=~512;
        target[119]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae6d14(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[1653]|=32;
    }else{
        int clearMask=~32;
        target[1653]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae6e5c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[618]|=32;
    }else{
        int clearMask=~32;
        target[618]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae70e8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[615]|=1;
    }else{
        int clearMask=~1;
        target[615]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae74a8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[1653]|=64;
    }else{
        int clearMask=~64;
        target[1653]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae7cd8(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[1653]|=128;
    }else{
        int clearMask=~128;
        target[1653]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae817c(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[616]|=128;
    }else{
        int clearMask=~128;
        target[616]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08ae8378(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[617]|=1;
    }else{
        int clearMask=~1;
        target[617]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08aea434(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[618]|=1;
    }else{
        int clearMask=~1;
        target[618]&=clearMask;
    }
    return 0;
}

int toggleByteFlag_08aea728(ScriptThread* t){
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    signed char* target=reinterpret_cast<signed char*>(resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]));
    if(scriptParameters_08bc7408[1]){
        target[618]|=128;
    }else{
        int clearMask=~128;
        target[618]&=clearMask;
    }
    return 0;
}
}
