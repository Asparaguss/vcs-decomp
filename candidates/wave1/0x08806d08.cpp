#include "../../src/script_state/script_state.hpp"
namespace clean_script_state {
extern "C" {
Value* scriptValueAt(State*,int);
void* scriptUserData(State*,int);
// A pointer view of a value: userdata yields the user block, tables, closures
// and states yield their object pointer, numbers and strings are not pointers.
void* scriptToPointer(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    if(!slot)return 0;
    switch(slot->type){
    case 5:return reinterpret_cast<void*>(slot->data.bits);
    case 6:return reinterpret_cast<void*>(slot->data.bits);
    case 8:return reinterpret_cast<void*>(slot->data.bits);
    case 2:
    case 7:return scriptUserData(state,index);
    default:return 0;
    }
}
}
}
