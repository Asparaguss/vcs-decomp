#include "../slots/slots.hpp"
// Visit the three primary slots before the alternate slots. The pointers may alias.
namespace clean_slots {
template<class T> inline void ageOne(T* slot){if(slot->age)--slot->age;}
extern "C" void ageSlots(World* w){
    ageOne(w->primary);ageOne(w->outgoing);ageOne(w->incoming);
    ageOne(w->alternate);ageOne(w->outgoingAlt);ageOne(w->incomingAlt);
}
}
