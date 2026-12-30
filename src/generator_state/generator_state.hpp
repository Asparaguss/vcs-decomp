#pragma once
#include "../name_lookup/name_lookup.hpp"
typedef unsigned short Half;
struct Generator {
    int model;
    float x,y,z,rotation;
    int primary,secondary;
    Byte force,alarm,door;
    Half minWait,maxWait;
    U next;
    int handle;
    Half uses;
    Byte blocked;
};
typedef char validLayout[sizeof(Generator)==48?1:-1];
extern "C" {
extern int generatorCount,enabledGenerators;
extern U D_08bb3b4c;
extern Byte generatorPhase,forcedGeneratorFrames;
Model* modelByKey(U,int*);
}
