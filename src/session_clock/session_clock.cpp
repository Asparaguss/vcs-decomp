#include "session_clock.hpp"
extern "C" Label playerName(Session*,int id){
    Player* p=playerById(players(),id);
    if(!p || !playerExists(players(),id))return fallbackName();
    const char* name=playerNameText(p)->data;
    Text t;
    initText(&t,name,stringBytes(name));
    if(!empty(t)){
        // Keep the original local buffers and caller-provided name length contract.
        char buffer[20];
        Half wide[12];
        formatPath(buffer,nameFormat,t.data);
        widenLabel(buffer,wide);
        return releaseResult(&t,narrowLabel(wide));
    }
    return releaseResult(&t,fallbackName());
}
extern "C" Label teamLabel(Session*,Half team){
    if(team==0){
        return narrowLabel(resolveLabel(labels(),teamNames[readByte_08adc7a4(&storage_08bc8fc0)].key));
    }else{
        return narrowLabel(resolveLabel(labels(),teamNames[readByte_08adc7b4(&storage_08bc8fc0)].key));
    }
}
extern "C" void advanceSessionClock(Session* s){
    if(!hub()->active || !s->running)return;
    for(int i=0;i<2;++i){
        // teamActive[i], preserving the base + slot + field address order.
        if(*(reinterpret_cast<Byte*>(s)+i+0x108))
            s->teamClock[i]-=U(D_08bb3b5c/50.0f*1000.0f);
    }
    if(D_08bb3b4c-s->stepTick>101){
        s->stepTick=D_08bb3b4c;
        s->elapsed+=101;
    }
    if(D_08bb3b4c-s->secondTick>1000){
        s->secondTick=D_08bb3b4c;
        if(!s->seconds && s->minutes){
            s->seconds=59;
            --s->minutes;
        }else if(s->seconds)--s->seconds;
        TimeMessage msg;
        writeTime(&msg,Byte(s->minutes),Byte(s->seconds),s->elapsed,s->teamClock[0],s->teamClock[1]);
        sendSessionEvent(s,&msg,-1);
        s->notified=1;
    }
}


