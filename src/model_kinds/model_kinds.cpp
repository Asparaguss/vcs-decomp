#include "../vehicle_model/vehicle_model.hpp"

namespace clean_vehicle {
extern "C" bool vehicleKind1Or2(int i)
{
    Model* m=model(i);
    if(!m)return false;
    int kind;
    if(m->type==6){
        kind=static_cast<VehicleModel*>(model(i))->kind;
        if(kind==1 || kind==2)return true;
    }
    return false;
}

extern "C" bool vehicleKind0(int i)
{
    Model* m=model(i);
    if(!m)return false;
    int kind;
    if(m->type==6){
        kind=static_cast<VehicleModel*>(model(i))->kind;
        if(kind==0)return true;
    }
    return false;
}

extern "C" bool vehicleKind5(int i)
{
    Model* m=model(i);
    if(!m)return false;
    int kind;
    if(m->type==6){
        kind=static_cast<VehicleModel*>(model(i))->kind;
        if(kind==5)return true;
    }
    return false;
}

extern "C" bool vehicleKind6(int i)
{
    Model* m=model(i);
    if(!m)return false;
    int kind;
    if(m->type==6){
        kind=static_cast<VehicleModel*>(model(i))->kind;
        if(kind==6)return true;
    }
    return false;
}

extern "C" bool vehicleKind8(int i)
{
    Model* m=model(i);
    if(!m)return false;
    int kind;
    if(m->type==6){
        kind=static_cast<VehicleModel*>(model(i))->kind;
        if(kind==8)return true;
    }
    return false;
}

extern "C" bool vehicleKind9(int i)
{
    Model* m=model(i);
    if(!m)return false;
    int kind;
    if(m->type==6){
        kind=static_cast<VehicleModel*>(model(i))->kind;
        if(kind==9)return true;
    }
    return false;
}
}
