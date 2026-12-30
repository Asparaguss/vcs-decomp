#ifndef CLEAN_READERS_HPP
#define CLEAN_READERS_HPP
#include "async_io.hpp"
#include "../slots/slots.hpp"
namespace clean_read {
typedef unsigned char Byte;
typedef unsigned short Half;
using clean_slots::World;
using clean_slots::Request;
using clean_slots::Primary;
using clean_slots::Image;
using clean_slots::lockCell;
using clean_slots::unlockCell;
using clean_slots::serviceCell;
using clean_slots::clearBits;
using clean_slots::setBits;
struct Area { Half x,y; U offset,bytes,pad; };
extern "C" {
extern char areaTag[12],sectorTag[16];
void areaCallback(U);
void sectorCallback(U);
void readPrimary(World*,Request*);
void readSecondary(World*,Area*);
}
}
#endif
