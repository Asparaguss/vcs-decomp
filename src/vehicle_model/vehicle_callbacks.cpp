#include "vehicle_callbacks.hpp"
namespace clean_vehicle {
extern "C" void setVehicleCallbacks(VehicleModel* m){
    int kind=m->kind;
    Object* clump=m->clump;
    if(kind==7)visitModelObjects(clump,setFarPart,0);
    else if(kind==4)visitModelObjects(clump,setRotorPart,0);
    else if(kind==5)visitModelObjects(clump,setPlanePart,0);
    else if(kind==2)visitModelObjects(clump,setBoatPart,int(clump));
    else if(kind==1)visitModelObjects(clump,setBoatPart,int(clump));
    else visitModelObjects(clump,setRoadPart,int(clump));
}
extern "C" Object* setFarPart(Object* p,int){
    const char* name=getMotionFrameName(reinterpret_cast<Level*>(p)->header.frame);
    void* geometry=reinterpret_cast<Level*>(p)->geometry;
    Byte alpha=0;
    visitLevelMaterials(geometry,checkVehicleAlpha,&alpha);
    if(findPartName(name,highName)){
        if(alpha)setPartRender(reinterpret_cast<Level*>(p),queueFarPart);
        else setPartRender(reinterpret_cast<Level*>(p),drawFarPart);
    }else if(findPartName(name,lowName)){
        if(alpha)setPartRender(reinterpret_cast<Level*>(p),queueMidPart);
        else setPartRender(reinterpret_cast<Level*>(p),drawMidPart);
    }else if(findPartName(name,distantName))setPartRender(reinterpret_cast<Level*>(p),drawDistantPart);
    else setPartRender(reinterpret_cast<Level*>(p),0);
    markVehicleDamage(reinterpret_cast<Level*>(p),0);
    return p;
}

}
