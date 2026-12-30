#include "services.hpp"
namespace clean_clients {
inline Model* model(int id){return id<modelCount?models[id]:0;}
extern "C" void initDistrict(District* d){
    d->first=0;
    d->second=0;
    d->timer=0;
}
extern "C" void showDistrict(District* d){
    if(readWord_089babbc(display())){
        writeWord_089bb278(display(),readWord_089babbc(display()));
    }else{
        U title;
        if(d->first)title=zoneName(d->first);
        else{
            title=reinterpret_cast<U>(d->second);
            if(title)title=zoneName(reinterpret_cast<Zone*>(title));
        }
        writeWord_089bb278(display(),title);
    }
}
extern "C" void trackVehicle(VehicleDisplay* v){
    Player* p=&playerTable[currentPlayerIndex];
    if(isInVehicle(p->actor))v->current=p->actor->vehicle;
    else v->current=0;
    showVehicle(v);
}
extern "C" void showVehicle(VehicleDisplay* v){
    if(v->current && v->current!=previousVehicle){
        const char* key=model(v->current->model)->key;
        U title=reinterpret_cast<U>(resolveLabel(labels(),key));
        writeWord_089bb260(display(),title);
    }else writeWord_089bb260(display(),0);
}
extern "C" void clearDisplays(){
    initDistrict(&district);
    clearClient_08aa3900(&client_08bf9ae0);
    clearClient_0893a860(&client_08c72308);
    clearWord_08953728(&transport);
}
extern "C" void updateDisplays(){
    updateDistrict(&district);
    updateClient_08aa3b90(&client_08bf9ae0);
    updateClient_0893a8a0(&client_08c72308);
    trackVehicle(&transport);
}
extern "C" void initializeDisplays(){
    initialize_089534ac(&district);
    initialize_08953700(&transport);
}
extern "C" void sectorCentre(Vec* out,float x,float y){
    const Vec& position=sceneCamera.position;
    // Camera height is rounded down to a 32 m boundary after a 16 m bias.
    float z=float(int(position.z+16.f)&~31);
    if(!Byte(mode()->value==2))z=0.f;
    if(collisionArea==3)z=-230.f;
    out->x=(x+0.5f-float(int(y)&1)*0.5f)*125.f+(-2400.f);
    out->y=(y+0.5f)*108.25f+(-2000.f);
    out->z=z;
}
}
