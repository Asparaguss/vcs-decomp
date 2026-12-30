#include "../script_labels/script_labels.hpp"
struct ObjectPool;
extern "C" {
extern ObjectPool* objectPool_08badef8;
U* resolveHandle_08b65c68(ObjectPool*,int);
extern ObjectPool* objectPool_08badefc;
U* resolveHandle_08b65cc4(ObjectPool*,int);

// Field suffixes are byte offsets. Only guarded assignments accept unresolved handles.
int vehicleSet48Bit19(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x48/4]|=(1u << 19);
    else {
        int clearMask=~(1 << 19);
        item[0x48/4]&=clearMask;
    }
    return 0;
}
int vehicleClear269Bit3(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        reinterpret_cast<char*>(item)[0x269]&=~(1 << 3);
    }else{
        int bits=(1 << 3);
        reinterpret_cast<char*>(item)[0x269]|=bits;
    }
    return 0;
}
int actorSet1c8Bit27(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x1c8/4]|=(1u << 27);
    else {
        int clearMask=~(1 << 27);
        item[0x1c8/4]&=clearMask;
    }
    return 0;
}
int actorSet1ccBit18(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x1cc/4]|=(1u << 18);
    else {
        int clearMask=~(1 << 18);
        item[0x1cc/4]&=clearMask;
    }
    return 0;
}
int actorClear1d0Bit9(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        item[0x1d0/4]&=~(1 << 9);
    }else{
        int bits=(1 << 9);
        item[0x1d0/4]|=bits;
    }
    return 0;
}
int actorSet1d0Bit24(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x1d0/4]|=(1u << 24);
    else {
        int clearMask=~(1 << 24);
        item[0x1d0/4]&=clearMask;
    }
    return 0;
}
int actorSet1d0Bit31(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x1d0/4]|=(1u << 31);
    else {
        U clearMask=~(1u << 31);
        item[0x1d0/4]&=clearMask;
    }
    return 0;
}
int actorClear1d4Bit0(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        item[0x1d4/4]&=~(1 << 0);
    }else{
        int bits=(1 << 0);
        item[0x1d4/4]|=bits;
    }
    return 0;
}
int actorSetPairedFlags(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        item[0x1d0/4]|=(1u << 26);
        item[0x1d4/4]|=(1u << 22);
    }else{
        U clear0=~(1u << 26);
        item[0x1d0/4]&=clear0;
        U clear1=~(1u << 22);
        item[0x1d4/4]&=clear1;
    }
    return 0;
}
}
