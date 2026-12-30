#pragma once
#include "scene_layout.hpp"
#include "../pressure/entity.hpp"
namespace clean_scene {
struct Reference {Reference* next;RemovedEntity** slot;};
struct RemovedEntity {
    Byte prefix[0x44];
    Reference* references;
    U reserved:1,kind:3,pad:15,active:1,high:12;
    bool enabled()const{return active!=0;}
    void setActive(bool v){active=v;}
    bool isType(U type)const{return kind==type;}
};
typedef char validReferences[sizeof(Reference)==8 && sizeof(RemovedEntity)==0x4c?1:-1];
struct Actor:clean_pressure::Entity {
    Byte pad[0x1f0-0x60];
    int anchorIndex;
    Actor* anchor;
    Byte rest[0x220-0x1f8];
};
extern "C" {
void registerReference(RemovedEntity*,RemovedEntity**);
void restoreReference(RemovedEntity*,RemovedEntity**);
}
}
