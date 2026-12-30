#include "../traffic/traffic.hpp"
namespace clean_zone_tables {
struct Index;
struct Entry;
}
namespace clean_zone_search {
using clean_traffic::Byte;
using clean_traffic::U;
using clean_traffic::Zone;
using clean_traffic::ZoneMap;
using clean_traffic::Vec;
using clean_zone_tables::Index;
using clean_zone_tables::Entry;
typedef unsigned short Half;
struct Region {
    Byte name[8];
    float low[3],high[3];
    int type,area;
    Half primary,secondary;
    Region* child;
    U reserved;
    Region* next;
};
// The index and point-query views share this 112-byte zone directory.
struct Search : ZoneMap {
    Half cursor,reserved;
    int lastArea;
    Region *districts,*traffic;
    Zone* values;
    Half districtCount,trafficCount;
    U unknown;
    Region* areas;
    short list[36];
    Half areaCount,listCount;
};
typedef char validLayout[sizeof(Region)==56 && sizeof(Search)==112 && sizeof(Zone)==72?1:-1];
extern "C" {
Entry* zoneAt10(Index*,Half);
Region* zoneAt0c(Search*,Half);
unsigned leaf_08a8daa0(unsigned,Byte*,Byte*);
short firstZoneLabel(Search*,const char*,int);

// The caller supplies an existing traffic key. The retail accessor narrows its
// result to 16 bits before indexing and does not reject the missing-key sentinel.
// The +0x10 helper uses the opaque index and entry types of zone_tables.
const Zone* zoneValuesByName(Search* map,const char* name,Byte primary)
{
    short i=firstZoneLabel(map,name,2);
    const Region* entry=reinterpret_cast<const Region*>(zoneAt10(reinterpret_cast<Index*>(map),i));
    if(entry){
        if(primary)return &map->values[entry->primary];
        return &map->values[entry->secondary];
    }
    return map->values;
}

// Return the position in the ordered district list. This can differ from
// the district number even for the first containing box.
short pointListIndex(Search* map,const Vec* point)
{
    Half i=0;
    for(;i<map->listCount;++i){
        if(leaf_08a8daa0(U(map),(Byte*)point,(Byte*)zoneAt0c(map,map->list[i])))return i;
    }
    return -1;
}

}
}
