#pragma once
typedef unsigned char Byte;
typedef unsigned int U;
typedef unsigned short Half;
#include "../script/labels.hpp"
using clean_labels::labels;
using clean_labels::resolveLabel;
struct Pad { Byte prefix[0x96]; Half mode; };
extern "C" {
void* fillBytes(void*,int,U);
Pad* controllerForPlayer(int);
const char* narrowControllerLabel(const Half*);
int formatPath(char*,const char*,...);
void widenLabel(const char*,Half*);
U stringBytes(const char*);
extern const char decimalFormat[3];
int controllerKey(const Half*,Half*);
}
