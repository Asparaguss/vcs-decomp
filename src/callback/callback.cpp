#include "callback.hpp"
namespace clean_world_owner {
extern "C" void* initWorldListener(ListenerRecord* storage,const Callback* method,Owner* target){
    Record* p=reinterpret_cast<Record*>(storage);
    Callback copy=*method;
    p->count=0;
    p->methods=vtable_08ba5c48;
    p->call=copy;
    p->target=target;
    return p;
}
}
