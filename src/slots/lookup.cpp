#include "slots.hpp"
namespace clean_slots {
// Bind against the manager's current table, then advance by resource records.
extern "C" Resource* resource12(World* world,U index){
    volatile World* w=world;
    Resource* row=w->table->rows;
    row+=index;
    return row;
}
extern "C" Resource* passSecond(World*,Resource* row){return row;}
}
