#include "../grid_checks/grid_checks.hpp"
#include "../clients/clients.hpp"
using clean_clients::Player;
using clean_clients::Ped;
using clean_clients::Vehicle;
using clean_clients::isInVehicle;
using clean_clients::previousVehicle;
struct ObjectPool;
static inline Vehicle* activeVehicle(Ped* actor){return actor->vehicle;}
extern "C" {
extern ObjectPool* objectPool_08badef8;
U* resolveHandle_08b65c68(ObjectPool*,int);
extern ObjectPool* objectPool_08badefc;
U* resolveHandle_08b65cc4(ObjectPool*,int);

Player* findPlayerActor(Ped*);
U leaf_08b01e00(Byte*);

// Offsets are measured in bytes. Resolvers return the pool object in words.
// Player handlers which read a player field expect the first player actor.
int actorClear280and894(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]);
    int ok=0;
    if(!item[0x280/4] && !item[0x894/4])ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int vehicleHas675Bits(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    int ok=0;
    if(reinterpret_cast<char*>(item)[0x675]&7)ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int vehicleMatch675Bits(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,2,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    int ok=0;
    if((reinterpret_cast<char*>(item)[0x675]&7)==scriptParameters_08bc7408[1])ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int vehicleFlagEc100(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* item=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    int ok=0;
    if(item && (item[0xec/4]&0x100u))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int actorVehicleModelSet(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    findPlayerActor(actor);
    int ok=0;
    if(isInVehicle(actor) && actor->vehicle){
        short model=actor->vehicle->model;
        if(model==226 || model==183 || model==-959 || model==-937)ok=1;
    }
    combineTest(t,ok!=0);
    return 0;
}
int playerVehicleKind4(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    Player* player=findPlayerActor(actor);
    int ok=0;
    if(isInVehicle(player->actor) && player->actor->vehicle &&
       leaf_08b01e00(reinterpret_cast<Byte*>(activeVehicle(player->actor)))==4)ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int playerVehicleKind3(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    Player* player=findPlayerActor(actor);
    int ok=0;
    if(isInVehicle(player->actor) && player->actor->vehicle &&
       leaf_08b01e00(reinterpret_cast<Byte*>(activeVehicle(player->actor)))==3)ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int playerVehicleKind5(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    Player* player=findPlayerActor(actor);
    int ok=0;
    if(isInVehicle(player->actor) && player->actor->vehicle &&
       leaf_08b01e00(reinterpret_cast<Byte*>(activeVehicle(player->actor)))==5)ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int playerVehicleKind5or3(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    Player* player=findPlayerActor(actor);
    int ok=0;
    if(isInVehicle(player->actor) && player->actor->vehicle &&
       (leaf_08b01e00(reinterpret_cast<Byte*>(activeVehicle(player->actor)))==5 ||
        leaf_08b01e00(reinterpret_cast<Byte*>(activeVehicle(player->actor)))==3))ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int playerInPreviousVehicle(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    Player* player=findPlayerActor(actor);
    int ok=0;
    if(isInVehicle(player->actor) && player->actor->vehicle &&
       activeVehicle(player->actor)==previousVehicle)ok=1;
    combineTest(t,ok!=0);
    return 0;
}
int scriptVehicleKind4(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    U* vehicle=resolveHandle_08b65cc4(objectPool_08badefc,scriptParameters_08bc7408[0]);
    int ok=0;
    if(leaf_08b01e00(reinterpret_cast<Byte*>(vehicle))==4)ok=1;
    combineTest(t,ok!=0);
    return 0;
}
}
