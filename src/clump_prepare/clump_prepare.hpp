#pragma once
#include "../clump_list/clump.hpp"
namespace clean_prepare {
using namespace clean_clump;
extern "C" {
Object* identity_08a534f8(Object*,int);
void prepareLevelMaterials(Level*);
void prepareClumpMaterials(Object*);
}
}
