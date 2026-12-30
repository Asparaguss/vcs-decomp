#ifndef VCS_SESSION_AREA_HPP
#define VCS_SESSION_AREA_HPP
#include "../session_clock/session.hpp"
namespace clean_district {struct Area;}
using clean_district::Area;
using clean_session::Session;
using clean_session::Hub;
using clean_session::Byte;
using clean_session::U;
extern "C" {
extern U areaServiceReady,cleanup_08bb1c68;
extern Area areaService;
extern Byte escapeStreamLock;
extern const char firstSessionPage[11];
extern Hub* service_08bb344c;
extern void* service_08bb3458;
void initAreaService(Area*);
void registerHandler_08b60680(U*);
void writeByte_0882e99c(Area*,U);
Byte readByte_0882e9b4(const Area*);
void loadMenuResources(Area*);
void writeByte_0882e9ac(Area*,int);
void resetMenuState(Area*,int);
void setSessionPage(Area*,const char*);
void clearByte_0882e98c(Area*);
void createService_08b65d8c();
void createService_08b66b84();
U constant_088739e4(void*);
}
static inline Area* area(){
    if(!areaServiceReady){
        areaServiceReady=1;
        initAreaService(&areaService);
        registerHandler_08b60680(&cleanup_08bb1c68);
    }
    return &areaService;
}
static inline Hub* hub(){
    if(!service_08bb344c)createService_08b65d8c();
    return service_08bb344c;
}
static inline void* service(){
    if(!service_08bb3458)createService_08b66b84();
    return service_08bb3458;
}
static inline bool connected(const Hub* h){
    // At 08ade120 the second test reloads the service slot. Other clients cache it.
    return (h->flags&1) || static_cast<Hub* volatile&>(service_08bb344c)->connected;
}

#endif
