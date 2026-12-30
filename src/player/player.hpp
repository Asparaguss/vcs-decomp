#ifndef VCS_CLEAN_PLAYER_HPP
#define VCS_CLEAN_PLAYER_HPP
#include "../collision/collision_exact.hpp"
namespace clean_pressure {struct Entity;}
// Partial player view. The wanted record continues beyond the observed prefix.
namespace clean_player {
typedef unsigned char Byte;
using vcs::clean_collision::Vec;
struct Wanted {Byte opaque[36];};
struct Entity {
    Vec right,forward,up,position;
    Byte gap[256];
    Vec velocity;
    Byte toKind[516];
    unsigned kind;
    Byte tail[296];
    Entity* car;
    Byte toOwner[0x530-0x484];
    clean_pressure::Entity* owner;
    Byte toWanted[0x8f0-0x534];
    Wanted wanted;
};
struct PlayerInfo { Entity* ped; Entity* alternate; Byte gap[344]; };
typedef char validLayout[sizeof(Entity)==0x914 && sizeof(PlayerInfo)==352 ? 1 : -1];
extern "C" {
extern PlayerInfo playerTable[];
Entity* playerState();
}
}
#endif
