#include "links.hpp"
#include "../handles/pool.hpp"
namespace clean_links {
extern "C" {
U* resolveHandle_08b65cc4(ObjectPool*,int);
U* resolveHandle_08b65c68(ObjectPool*,int);
U* resolveHandle_08b65d28(ObjectPool*,int);

void setRadarFlag(Radar* radar,U index,Byte enabled)
{
    const int* row=reinterpret_cast<const int*>(reinterpret_cast<const Byte*>(radar->words)+index*48);
    switch(row[0x274/4]){
    case 1:{
        U* record=resolveHandle_08b65cc4(objectPool_08badefc,row[0x278/4]);
        if(record)record[18]=(record[18]&~(1u<<22))|((enabled&1u)<<22);
        break;
    }
    case 2:{
        U* record=resolveHandle_08b65c68(objectPool_08badef8,row[0x278/4]);
        if(record)record[18]=(record[18]&~(1u<<22))|((enabled&1u)<<22);
        break;
    }
    case 3:{
        U* record=resolveHandle_08b65d28(objectPool_08badf08,row[0x278/4]);
        if(record)record[18]=(record[18]&~(1u<<22))|((enabled&1u)<<22);
    }
    }
}
void clearRadarLinks(Radar* radar,int kind,int handle)
{
    U i=0;
    for(;i<75;++i){
        if(radar->data.link[i].kind==kind && radar->data.link[i].handle==handle){
            setRadarFlag(radar,i,0);
            radar->data.link[i].flags&=~4;
            radar->data.link[i].flags&=~16;
            radar->data.link[i].kind=0;
            radar->data.link[i].flags&=~224;
            radar->data.link[i].marker=0;
        }
    }
}
}
 }
