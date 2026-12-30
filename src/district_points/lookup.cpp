#include "../traffic/traffic.hpp"
namespace clean_point_zone {
using clean_traffic::ZoneMap;
using clean_traffic::Zone;
using clean_traffic::Vec;
using clean_traffic::Byte;
using clean_traffic::U;
using vcs::clean_collision::formatPath;
using vcs::clean_collision::collisionArea;
typedef unsigned short Half;
struct Region {
    Byte name[8];
    float low[3],high[3];
    int type,area;
    Half primary,secondary;
    Region* child;
    unsigned reserved;
    Region* next;
};
struct Directory : ZoneMap {
    Byte reserved0[4];
    mutable int lastArea;
    Region *districts,*traffic;
    Zone* values;
    Half districtCount,trafficCount;
    unsigned reserved;
    Region* areas;
    Byte reserved1[72];
    Half areaCount;
    Half reserved2;
};
typedef char validLayout[sizeof(Region)==56 && sizeof(Directory)==112 ? 1:-1];
extern "C" {
unsigned leaf_08a8daa0(unsigned,Byte*,Byte*);
extern const char zoneWarning[];
const Region* findTraffic(const ZoneMap*,const Vec*);

// leaf_08a8daa0 reads the point and the six bound coordinates through its
// established byte-pointer ABI. It does not modify either borrowed object.
// The first entry is the fallback even after an out-of-bounds diagnostic.

const Region* findDistrict(const ZoneMap* map,const Vec* pos)
{
    if(!leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)static_cast<const Directory*>(map)->districts)){
        char buffer[100];
        formatPath(buffer,zoneWarning,pos->x,pos->y,pos->z);
    }
    const Region* found=static_cast<const Directory*>(map)->districts;
    for(Half i=1;i<static_cast<const Directory*>(map)->districtCount;++i){
        if(leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)&static_cast<const Directory*>(map)->districts[i])){
            found=&static_cast<const Directory*>(map)->districts[i];
            break;
        }
    }
    return found;
}

const Region* findTraffic(const ZoneMap* map,const Vec* pos)
{
    if(!leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)static_cast<const Directory*>(map)->traffic)){
        char buffer[100];
        formatPath(buffer,zoneWarning,pos->x,pos->y,pos->z);
    }
    const Region* found=static_cast<const Directory*>(map)->traffic;
    for(Half i=1;i<static_cast<const Directory*>(map)->trafficCount;++i){
        if(leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)&static_cast<const Directory*>(map)->traffic[i])){
            found=&static_cast<const Directory*>(map)->traffic[i];
            break;
        }
    }
    return found;
}

// On a hit, descend even if the group filter does not retain the node.
// On a miss, advance through siblings instead.

const Region* findZoneTree(const ZoneMap* map,const Vec* pos,Byte group0,Byte group1)
{
    const Region* result;
    leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)static_cast<const Directory*>(map)->districts);
    const Region* base=static_cast<const Directory*>(map)->districts;
    if((group0 && base->type==0)||(group1 && base->type==1))result=base;
    else result=0;
    const Region* node=base->child;
    bool done=false;
    while(!done){
        if(!node)done=true;
        else if(leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)node)){
            if((group0 && node->type==0)||(group1 && node->type==1))result=node;
            node=node->child;
        }else node=node->next;
    }
    return result;
}

const Zone* zoneValuesAt(const ZoneMap* map,const Vec* pos,Byte primary)
{
    const Region* item=findTraffic(map,pos);
    if(item){
        if(primary)return &static_cast<const Directory*>(map)->values[item->primary];
        return &static_cast<const Directory*>(map)->values[item->secondary];
    }
    return static_cast<const Directory*>(map)->values;
}

// The manager caches every containing area index. An exact current-area
// match returns immediately. Otherwise the last id in [1,3] wins.

int detectArea(const ZoneMap* map,const Vec* pos)
{
    if(!leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)static_cast<const Directory*>(map)->areas)){
        char buffer[100];
        formatPath(buffer,zoneWarning,pos->x,pos->y,pos->z);
    }
    Half i=1;
    int result=0;
    if(pos->z<=-100.f)return 3;
    for(;i<static_cast<const Directory*>(map)->areaCount;++i){
        if(leaf_08a8daa0(unsigned(map),(Byte*)pos,(Byte*)&static_cast<const Directory*>(map)->areas[i])){
            int id=static_cast<const Directory*>(map)->areas[i].area;
            static_cast<const Directory*>(map)->lastArea=i;
            if(id==collisionArea)return id;
            if(id>0 && id<4)result=id;
        }
    }
    return result;
}
}
}
