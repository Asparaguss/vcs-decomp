#include "../script_labels/script_labels.hpp"
struct ObjectPool;
extern "C" {
extern ObjectPool* objectPool_08badef8;
U* resolveHandle_08b65c68(ObjectPool*,int);
extern ObjectPool* objectPool_08badefc;
U* resolveHandle_08b65cc4(ObjectPool*,int);

// Field suffixes are byte offsets. Each source handle must resolve to a valid object.
int actorSet1d8Bit6(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x1d8/4]|=(1u << 6);
    else {
        int clearMask=~(1 << 6);
        item[0x1d8/4]&=clearMask;
    }
    return 0;
}
int vehicleClear268Bit0(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1]){
        int clearMask=~(1 << 0);
        reinterpret_cast<char*>(item)[0x268]&=clearMask;
    }
    else reinterpret_cast<char*>(item)[0x268]|=(1 << 0);
    return 0;
}
int vehicleSet48Bit30(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x48/4]|=(1u << 30);
    else {
        int clearMask=~(1 << 30);
        item[0x48/4]&=clearMask;
    }
    return 0;
}
int actorSet48Bit30(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    if(scriptParameters_08bc7408[1])item[0x48/4]|=(1u << 30);
    else {
        int clearMask=~(1 << 30);
        item[0x48/4]&=clearMask;
    }
    return 0;
}
}
