#include "manager.hpp"
namespace clean_read {
extern "C" {
void pauseReads(Reader* r,U pause,Byte block){
    U value=pause;
    lockChannels(r);
    r->pause=value;
    int wait=r->pause && r->running;
    wait&=block!=0;
    setBits(r->event,1);
    unlockChannels(r);
    if(wait)waitReadIdle(r);
}
}
}
