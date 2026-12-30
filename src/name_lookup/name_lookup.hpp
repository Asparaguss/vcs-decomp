#pragma once
typedef unsigned char Byte;
typedef unsigned int U;
#include "../pressure/entity.hpp"
using clean_pressure::Model;
extern "C" {
extern const char characterFlags[];
extern const U nameCrcTable[256];
extern Model** models;
extern int modelCount;
U nameKey(const char*);
}
