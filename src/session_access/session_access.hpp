#pragma once
#include "../session_clock/session.hpp"
using namespace clean_session;
struct Message {Half size; Byte kind,value;};
struct Color {Byte r,g,b,a;};
extern "C" {
extern Players* service_08bb3450;
extern Color playerColors[16];
extern Byte selectionMessage;
void createService_08b65de8();
void updatePlayerTime(Players*,int,int);
bool localLinkHas(Link*,int);
bool playerLinkHas(Link*,int,int);
Object* sessionObject(Session*,int,Half);
bool playerExists(Players*,int);
Player* playerById(Players*,Byte);
Player* playerAt(Players*,Byte);
void enqueueSessionData(Link*,const void*,int);
void enqueueSessionEvent(Link*,const void*,int);
int readWord_08adc774(const Session*);
int readWord_08add684(const Session*);
int readWord_08add68c(const Session*);
Half playerTeam(Session*,int);
Color* teamColor(Session*,Half);
}
static inline Players* players(){
    if(!service_08bb3450)createService_08b65de8();
    return service_08bb3450;
}
static inline Byte count(Players* p){return p->last-p->first;}
static inline int checkedId(Session* s,int id){
    if(id<0)return s->link->index;
    return id;
}
