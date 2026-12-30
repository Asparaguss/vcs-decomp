#ifndef VCS_CLEAN_CAMERA_VIEW_HPP
#define VCS_CLEAN_CAMERA_VIEW_HPP
#include "../player/player.hpp"
#include "../actions_core/actions.hpp"
namespace clean_player {
extern "C" {
    Entity* currentVehicle();
    extern Byte currentPlayerIndex;
}
}
namespace clean_actions {
typedef int Quad __attribute__((mode(V4SF)));
struct V4 {float x,y,z,w;};
union Point {V4 v;Quad q;};
}
namespace clean_view {
using original::Camera;
using clean_player::Entity;
using clean_player::playerTable;
using clean_player::currentPlayerIndex;
using clean_player::playerState;
using clean_player::currentVehicle;
using clean_actions::Actor;
using clean_actions::Byte;
using clean_actions::Point;
using clean_actions::U;
using clean_actions::D_08bb3b5c;
struct Slot {
    short mode;
    Byte toPosition[0x20-2];
    Point position;
    Byte toSubject[0x70-0x30];
    Entity* subject;
    int look;
    Byte toScript[0xa8-0x78];
    U script;
    Byte toCursor[0x108-0xac];
    float cursor;
    Byte rest[0x260-0x10c];
};
struct Projection;
struct View {
    Byte base[0x50];
    Byte active,toProgress[3];
    float progress;
    Byte alignPed,field59,start,toSlots[0x70-0x5b];
    Slot slots[3];
    Byte toSpecial[0x79c-0x790];
    Byte special,toRequest[0x7b8-0x79d];
    short request,field7ba;
    Projection* projection;
    Entity* entity;
    Byte toRestore[0x7e0-0x7c4];
    Byte restore,padRestore[3];
    float smoothing;
    Byte toOffset[8];
    Point offset;
    int owner;
    Byte smoothingFlag,toAlign[4],alignCar,lock,toFollow[0x815-0x80b];
    Byte follow,fixed,field817,hasZoom,updated,field81a,toPrimary[4];
    Byte primary,secondary,field821,recenter,overrideA,overrideB;
    Byte toHeading[0x874-0x825];
    float heading,extra[2],range;
    float zoom,field888,height,field890,angle;
    Byte toAim[0x8d0-0x898];
    Point aim,focus,from,up;
    Byte toFade[0xa50-0x910];
    Byte fading,fadePending,pad[2];
    float alpha;
    Byte resetUp,fielda59,fielda5a,toMatrix[0xa60-0xa5b];
    Point frame[4];
    Byte toDuration[0xaf4-0xaa0];
    float duration;
    Byte toDirection[0xb18-0xaf8];
    short direction,fieldb1a;
    int shotIndex;
    short mode,fieldb22,transition,fieldb26;
};
struct TypeFlags {
    Byte base[0x48];
    U flags;
    bool ped()const{return (flags&14)==6;}
    bool vehicle()const{return (flags&14)==4;}
};
typedef char validLayout[sizeof(Slot)==0x260 && sizeof(Point)==16 && sizeof(View)==0xb30?1:-1];
inline View* view(Camera* camera){return reinterpret_cast<View*>(camera);}
inline Entity* player(){return playerTable[currentPlayerIndex].ped;}
inline int status(Entity* e){return reinterpret_cast<Actor*>(e)->status;}
inline const TypeFlags* typeFlags(Entity* e){return reinterpret_cast<const TypeFlags*>(e);}
extern "C" {
    Entity* actionVehicle(Entity*);
    extern Byte fadeRed,fadeGreen,fadeBlue,fadeAlpha;
}
}
#endif
