#include "../memory/allocator.hpp"
#include "../player/player.hpp"
#include "../clients/vehicle.hpp"
#include "../handles/pool.hpp"
#include "../radar_links/links.hpp"
using clean_links::Radar;
using clean_links::clearRadarLinks;
using clean_clients::previousVehicle;
using clean_player::playerTable;
using namespace clean_heap;
using clean_clients::Vehicle;
using clean_player::PlayerInfo;
using vcs::clean_collision::Vec;
typedef char validLayout[sizeof(PlayerInfo)==352 && sizeof(Vehicle)==0x266 ? 1 : -1];
extern "C" {
extern Byte transitionReady,transitionActive;
extern U transitionCounter;
extern Byte currentPlayerIndex;
extern Byte D_08bb3b40,D_08bb3b41;
extern U gameDay;
extern U scriptVehicles,trafficVehicles;
extern void* service_08bb343c;
void snapshotClock();
void syncImages();
void cancelIdleReads();
void clearDistantEntities(const Vec*);
void updateClock();
void focusCollisionBanks(const Vec*,int);
void setGameClock(Byte,Byte);
void ageTimers(U);
void createRadarService();
int makeVehicleHandle(ObjectPool*,Byte*);

void resetTransition()
{
    transitionReady=1;
    transitionActive=0;
    previousVehicle=0;
    transitionCounter=0;
}
void refreshStreaming(const Vec* position)
{
    snapshotClock();
    syncImages();
    cancelIdleReads();
    clearDistantEntities(position);
    updateClock();
    focusCollisionBanks(&playerTable[currentPlayerIndex].ped->position,0);
}
void addGameMinutes(int delta)
{
    int minute=D_08bb3b41+delta;
    int hour=D_08bb3b40;
    while(minute>=60){minute-=60;++hour;}
    while(hour>=24){hour-=24;++gameDay;}
    setGameClock(Byte(hour),Byte(minute));
    ageTimers(U(delta)*1000);
}
void subtractGameMinutes(int delta)
{
    int minute=D_08bb3b41;
    int hour=D_08bb3b40;
    minute-=delta;
    while(minute<0){minute+=60;--hour;}
    while(hour<0){hour+=24;--gameDay;}
    setGameClock(Byte(hour),Byte(minute));
}
static inline Radar* radar()
{
    if(!service_08bb343c)createRadarService();
    return static_cast<Radar*>(service_08bb343c);
}
void clearPreviousVehicle()
{
    if(previousVehicle){
        if(previousVehicle->source==2){
            previousVehicle->source=1;
            --scriptVehicles;
            ++trafficVehicles;
        }
        clearRadarLinks(radar(),1,makeVehicleHandle(objectPool_08badefc,reinterpret_cast<Byte*>(previousVehicle)));
        previousVehicle=0;
    }
    transitionActive=0;
}
}
