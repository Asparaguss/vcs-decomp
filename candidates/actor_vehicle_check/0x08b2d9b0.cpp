#include "../../src/script_labels/script_labels.hpp"
#include "../../src/clients/clients.hpp"
using clean_clients::Ped;
using clean_clients::Vehicle;
using clean_clients::isInVehicle;
struct ObjectPool;
// Same condition update as combineTest in grid_checks.hpp. It is a class
// member here because a file-scope static inline also emits an out-of-line
// copy, which the candidate checker rejects as an undeclared symbol.
struct Condition {
    static void combine(ScriptThread* t,bool ok){
        bool result=ok!=bool(t->inverted);
        if(!t->remaining)t->accepted=result;
        else if(t->remaining--<=8)t->accepted=result&bool(t->accepted);
        else{
            t->accepted=result|bool(t->accepted);
            if(t->remaining<21)t->remaining=0;
        }
    }
};
extern "C" {
extern ObjectPool* objectPool_08badef8;
U* resolveHandle_08b65c68(ObjectPool*,int);
U leaf_08b01ba4(Byte*);

// True when the actor rides a vehicle whose model is in the leaf_08b01ba4
// set, except model 219.
int actorVehicleInModelSetNot219(ScriptThread* t)
{
    collectParameters_0886589c(t,&t->cursor,1,scriptParameters_08bc7408);
    Ped* actor=reinterpret_cast<Ped*>(resolveHandle_08b65c68(objectPool_08badef8,scriptParameters_08bc7408[0]));
    int ok=0;
    if(isInVehicle(actor) && actor->vehicle &&
       leaf_08b01ba4(reinterpret_cast<Byte*>(actor->vehicle)) &&
       actor->vehicle->model!=219)ok=1;
    Condition::combine(t,ok!=0);
    return 0;
}
}
