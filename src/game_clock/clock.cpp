#include "../memory/allocator.hpp"
using namespace clean_heap;
struct TimerSlot {Byte prefix[0x30];U remaining;Byte unknown[4];Byte state;Byte tail[7];};
typedef char validLayout[sizeof(TimerSlot)==64 ? 1 : -1];
extern "C" {
extern U D_08bb3b4c,clockStart;
extern Byte D_08bb3b40,D_08bb3b41;
extern unsigned short clockSeconds;
extern TimerSlot timerSlots[336];
void setGameClock(Byte hours,Byte minutes)
{
    clockStart=D_08bb3b4c;
    clockSeconds=0;
    D_08bb3b40=hours%24;
    D_08bb3b41=minutes%60;
}
void ageTimers(U delta)
{
    int i=0;
    TimerSlot* t=timerSlots;
    for(;i<336;++i,++t){
        if(t->state!=0 && t->state!=12){
            if(delta<t->remaining){t->remaining-=delta;continue;}
            else t->remaining=0;
        }
    }
}
}
