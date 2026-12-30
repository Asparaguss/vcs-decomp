#include "area.hpp"
namespace clean_slots {
extern "C" void readArea(World*,void* payload){
    Record pair;
    U flags=0;
    pair.kind=0x41524541u;
    pair.info=0;
    pair.value=openArea(&pair,payload,flags);
}
}
