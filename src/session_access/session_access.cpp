#include "session_access.hpp"
extern "C" void applyPlayerTime(Session*,int id,int dt){updatePlayerTime(players(),id,dt);}
extern "C" bool testLocalLink(Session* s,int id){return localLinkHas(s->link,id);}
extern "C" bool testPlayerLink(Session* s,int id,int key){return playerLinkHas(s->link,id,key);}
extern "C" Object* getPrimaryPlayerObject(Session* s,int id){
    return sessionObject(s,checkedId(s,id),0);
}
extern "C" Object* getSecondPlayerObject(Session* s,int id){
    return sessionObject(s,checkedId(s,id),1);
}
extern "C" bool hasPlayer(Session*,int id){return playerExists(players(),id);}
extern "C" bool unbalancedTeams(Session* s){
    if(!s->teamMode)return false;
    int a=0,b=0;
    for(int i=0;i<count(players());++i){
        Player* p=playerAt(players(),i);
        if(playerTeam(s,p->id)==0)++a;
        else if(playerTeam(s,p->id)==1)++b;
        else return true;
    }
    if(a>0 && b>0)return false;
    return true;
}
extern "C" void setSelection(Session* s,U id){if(id>=12)id=11;s->selection=id;}
extern "C" Color* teamColor(Session*,Half team){return &playerColors[team&15];}
extern "C" Color* colorByIndex(Session*,Half index){return &playerColors[index];}
extern "C" Color* playerColor(Session* s,Byte id){
    if(s->mode==5){
        if(id==s->selected)return playerColors;
        return &playerColors[2];
    }
    return &playerColors[id&15];
}
extern "C" void sendSessionData(Session* s,const void* p,int dest){if(s->connected)enqueueSessionData(s->link,p,dest);}
extern "C" void sendSessionEvent(Session* s,const void* p,int dest){if(s->connected)enqueueSessionEvent(s->link,p,dest);}
extern "C" Byte sessionPlayerCount(Session*){return count(players());}
extern "C" bool sessionExpired(Session* s){
    if(readWord_08adc774(s)>0 && readWord_08add684(s)==0 && readWord_08add68c(s)==0 && s->notified==1)return true;
    return false;
}
extern "C" void selectPlayer(Session* s,Byte id,bool post){
    s->selected=id;
    if(post){
        Message msg;
        msg.size=sizeof(msg);
        msg.kind=selectionMessage;
        msg.value=id;
        sendSessionEvent(s,&msg,-1);
    }
}
extern "C" Byte selectedPlayer(Session* s){return s->selected;}
extern "C" Byte sessionStatus(Session* s,int id){if(id<8)return *(reinterpret_cast<Byte*>(s)+id);return 1;}
extern "C" Byte playerReady(Session*,Byte id){return playerById(players(),id)->ready;}
extern "C" void markPlayerReady(Session*,Byte id){playerById(players(),id)->ready=1;}
extern "C" void markSessionSlot(Session* s,Byte id){Byte selected=1<<id;
    s->marks|=selected;}
