#include "player.hpp"
namespace original { struct Camera; extern "C" Camera sceneCamera; }
namespace clean_player {
extern "C" {
extern Byte currentPlayerIndex,scriptToggle_08bb32b9;
int isInVehicle(Entity*);

Entity* playerState(){ return playerTable[currentPlayerIndex].ped; }

Entity* currentVehicle(){
    if(playerTable[currentPlayerIndex].ped && isInVehicle(playerTable[currentPlayerIndex].ped))
        return playerTable[currentPlayerIndex].ped->car;
    return 0;
}

Entity* vehicleOfTypeThree(){
    if(currentVehicle() && currentVehicle()->kind==3)return currentVehicle();
    return 0;
}

Vec* playerVelocity(){
    int riding=isInVehicle(playerTable[currentPlayerIndex].ped);
    Entity* p=playerTable[currentPlayerIndex].ped;
    if(riding && p->car)return &static_cast<volatile Entity*>(p)->car->velocity;
    return &p->velocity;
}

// The indexed entry still consults the active player's vehicle.
Vec* positionForPlayer(int i){
    if(scriptToggle_08bb32b9)return &reinterpret_cast<Entity*>(&original::sceneCamera)->position;
    if(playerTable[i].alternate)return &playerTable[i].alternate->position;
    if(currentVehicle())return &currentVehicle()->position;
    return &playerTable[i].ped->position;
}

Vec* currentPosition(){
    if(scriptToggle_08bb32b9)return &reinterpret_cast<Entity*>(&original::sceneCamera)->position;
    if(playerTable[currentPlayerIndex].alternate)return &playerTable[currentPlayerIndex].alternate->position;
    if(currentVehicle())return &currentVehicle()->position;
    return &playerTable[currentPlayerIndex].ped->position;
}
}
}
