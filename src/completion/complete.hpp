#ifndef VCS_CLEAN_COMPLETION_HPP
#define VCS_CLEAN_COMPLETION_HPP
#include "../slots/slots.hpp"
namespace clean_slots {
struct Image;
// Incoming image pointers begin at offset 32 after the common Slot header.
typedef Primary IncomingSlot;
struct Pair {
    Descriptor desc;
    void* value;
    Pair(Request*,void*);
    bool okay(){return value!=0;}
};
typedef char validReadLayout[sizeof(IncomingSlot)==0xa0 && sizeof(Pair)==12 ? 1 : -1];
extern "C" {
int readResult(U,int*);
void openRecord(Pair*,Request*,void*);
void queueGroups(World*);
void readArea(World*,void*);
void startRead(World*,const Job*);
void readComplete(World*,U);
}
}
#endif
