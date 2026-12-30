#include "service.hpp"
namespace clean_slots {
// A poll can return immediately. A wait keeps servicing the device
// until pending status changes, then consumes the same event bits.
extern "C" void serviceCell(World* w,Byte wait){
    const U pending=0x800201afu;
    U event;
    U status;
    if(!wait){
        status=pollBits(w->event,3,17,&event);
        if(status==pending)return;
    }else{
        ioWaitFlag=0;
        serviceEvents();
        for(;;){
            serviceEvents();
            advanceDevice();
            if((w->incoming->available() && !w->primaryInput()->valid()) ||
               (w->incomingAlt->available() && !w->areaInput()->valid()))
                setBits(w->event,2);
            status=pollBits(w->event,3,17,&event);
            if(status!=pending)break;
            delayThread(1000);
        }
    }
    clearBits(w->event,0);
    if((w->cancel|status) || event&2)resetQueue(w);
}
}
