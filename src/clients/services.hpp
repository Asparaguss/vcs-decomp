#ifndef VCS_WINDOW_SERVICES_HPP
#define VCS_WINDOW_SERVICES_HPP
#include "clients.hpp"
namespace clean_clients {
inline U* display(){
    if(!service_08bb3438)createService_08b657e8();
    return service_08bb3438;
}
inline Mode* mode(){
    if(!service_08bb345c)createService_08b66dbc();
    return service_08bb345c;
}
inline Text* labels(){
    if(!labelService){
        Text* next=0;
        Text* p=static_cast<Text*>(reserveObject(sizeof(Text)));
        if(p){initLabelService(p);next=p;}
        labelService=next;
    }
    return labelService;
}
}
#endif
