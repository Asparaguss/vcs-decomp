#include "../clients/services.hpp"
namespace clean_player {
struct Entity;
extern "C" Entity* playerState();
extern "C" Entity* currentVehicle();
}
namespace clean_clients {
using clean_player::Entity;
using clean_player::playerState;
using clean_player::currentVehicle;

extern "C" {
extern const char key_CHEAT2[7],key_CHEAT3[7],key_CHEAT4[7],key_CHEAT6[7];
void displayLabel(U*,const unsigned short*,int,int,int);
void giveEquipment(Entity*,int,int,int);
void repairStatus(Byte*,int);
}

static inline void announce(const char* key)
{
    U* ui=display();
    const unsigned short* message=resolveLabel(labels(),key);
    displayLabel(ui,message,1,0,1);
}
struct PlayerStats {
    Byte base[0x4e4];
    float health,armour;
    Byte gap[0x910-0x4ec];
    int pursuit;
};
struct VehicleStats {
    Byte base[0x27c];
    float health;
    Byte gap[0x354-0x280];
    U status;
    Byte tail[0x3b0-0x358];
    Byte damage[1];
};
static inline PlayerStats* playerStats(){return reinterpret_cast<PlayerStats*>(playerState());}
static inline VehicleStats* vehicleStats(){return reinterpret_cast<VehicleStats*>(currentVehicle());}
extern "C" {
int grantEquipment()
{
    announce(key_CHEAT2);
    giveEquipment(playerState(),6,0,1);
    giveEquipment(playerState(),19,100,1);
    giveEquipment(playerState(),25,100,1);
    giveEquipment(playerState(),21,20,1);
    giveEquipment(playerState(),30,5,1);
    giveEquipment(playerState(),18,5,1);
    giveEquipment(playerState(),17,5,1);
    giveEquipment(playerState(),12,5,1);
    giveEquipment(playerState(),33,200,1);
    return 0;
}
int grantCash()
{
    Player* p=&playerTable[currentPlayerIndex];
    p->cash+=250000;
    announce(key_CHEAT6);
    return 0;
}
int restoreArmour()
{
    announce(key_CHEAT4);
    playerStats()->armour=100.f;
    return 0;
}
int restoreHealth()
{
    announce(key_CHEAT3);
    playerStats()->health=100.f;
    if(currentVehicle()){
        vehicleStats()->health=1000.f;
        if(!vehicleStats()->status)
            repairStatus(vehicleStats()->damage,0);
    }
    return 0;
}
}
}
