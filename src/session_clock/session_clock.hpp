#pragma once
#include "session.hpp"
using namespace clean_session;
extern "C" {
extern Players* service_08bb3450;
extern Hub* service_08bb344c;
extern Session storage_08bc8fc0;
extern Byte timerMessage;
extern U D_08bb3b4c;
extern float D_08bb3b5c;
void createService_08b65de8();
void createService_08b65d8c();
bool playerExists(Players*,int);
Player* playerById(Players*,Byte);
U stringBytes(const char*);
void sendSessionEvent(Session*,const void*,int);
typedef const char* Label;
}
static inline Players* players(){
    if(!service_08bb3450)createService_08b65de8();
    return service_08bb3450;
}
static inline Hub* hub(){
    if(!service_08bb344c)createService_08b65d8c();
    return service_08bb344c;
}
struct LabelService;
struct TeamName {const char* key; U field;};
struct Heap;
extern "C" {
extern LabelService* labelService;
extern TeamName teamNames[10];
extern char noPlayerLabel[8],nameFormat[4],emptyText;
extern Heap object_08bc6500;
void* reserveObject(U);
LabelService* initLabelService(LabelService*);
const Half* resolveLabel(LabelService*,const char*);
Label narrowLabel(const Half*);
void widenLabel(const char*,Half*);
Text* playerNameText(Player*);
void initText(Text*,const char*,U);
void formatPath(char*,const char*,...);
void releaseImage(Heap*,void*);
Byte readByte_08adc7a4(const Session*);
Byte readByte_08adc7b4(const Session*);
}
static inline LabelService* labels(){
    if(!labelService){
        LabelService* result=0;
        LabelService* p=static_cast<LabelService*>(reserveObject(0x994));
        if(p){
            initLabelService(p);
            result=p;
        }
        labelService=result;
    }
    return labelService;
}
static inline Label fallbackName(){return narrowLabel(resolveLabel(labels(),noPlayerLabel));}
static inline void finishText(Text* t){if(t->data!=&emptyText)releaseImage(&object_08bc6500,t->data);}
#pragma pack(1)
struct TimeMessage {
    Half size;
    Byte kind,minutes,seconds;
    U elapsed,first,second;
};
#pragma pack()
static inline bool empty(const Text& t){return t.size==0;}
static inline void writeTime(TimeMessage* m,U mins,U secs,U elapsed,U one,U two){
    m->size=sizeof(*m);
    m->kind=timerMessage;
    m->minutes=mins;
    m->seconds=secs;
    m->elapsed=elapsed;
    m->first=one;
    m->second=two;
}
static inline Label releaseResult(Text* t,Label result){
    finishText(t);
    return result;
}


