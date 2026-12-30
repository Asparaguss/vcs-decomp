#include "../traffic/traffic.hpp"
namespace clean_zone_tables {
using clean_traffic::Zone;
using clean_traffic::ZoneMap;
typedef unsigned char Byte;
typedef unsigned short Half;

// The accessor reads the table at +10h. Its 56-byte entries hold two record indices.
struct Entry {
    Byte prefix[40];
    Half primary,secondary;
    Byte tail[12];
};
struct Index : ZoneMap {
    Byte prefix[12];
    Entry* entries;
    Zone* values;
};
typedef char validLayout[sizeof(Entry)==56 && sizeof(Index)==24 && sizeof(Zone)==72 ? 1:-1];
extern "C" {
Entry* zoneAt10(Index*,Half);

// The input arrays contain signed deltas. Prefix sums wrap on each halfword store.

void setZoneCounts(Index* map,int i,Byte primary,const short* counts)
{
    Entry* entry=zoneAt10(map,i);
    Zone* out=primary ? &map->values[entry->primary] : &map->values[entry->secondary];
    out->field[1]=counts[0];
    for(int j=1;j<13;++j)out->field[1+j]=counts[j]+out->field[j];
}

void setZoneWeights(Index* map,int i,Byte primary,short total,short base,const short* weights)
{
    Entry* entry=zoneAt10(map,i);
    Zone* out=primary ? &map->values[entry->primary] : &map->values[entry->secondary];
    out->field[0]=total;
    out->field[23]=base;
    out->field[14]=base+weights[0];
    for(int j=1;j<9;++j)out->field[14+j]=weights[j]+out->field[13+j];
}

// The caller sign-extends each script value. Arguments from w4 onward arrive on
// the stack as full words. Each value is narrowed when stored into the record.

void setZoneDistribution(Index* map,int i,Byte primary,short total,
                         short w0,short w1,short w2,short w3,
                         int w4,int w5,int w6,int w7,int w8,int base)
{
    Entry* entry=zoneAt10(map,i);
    Zone* out=primary ? &map->values[entry->primary] : &map->values[entry->secondary];
    out->field[24]=total;
    out->field[34]=base;
    out->field[25]=w0;
    out->field[26]=w1;
    out->field[27]=w2;
    out->field[28]=w3;
    out->field[29]=w4;
    out->field[30]=w5;
    out->field[31]=w6;
    out->field[32]=w7;
    out->field[33]=w8;
    out->field[25]+=out->field[34];
    for(int j=1;j<9;++j)out->field[25+j]+=out->field[24+j];
}

void setZoneField0(Index* map,Half i,Byte primary,Half value)
{
    Entry* entry=zoneAt10(map,i);
    Zone* out=primary ? &map->values[entry->primary] : &map->values[entry->secondary];
    out->field[0]=value;
}

void setZoneField24(Index* map,Half i,Byte primary,Half value)
{
    Entry* entry=zoneAt10(map,i);
    Zone* out=primary ? &map->values[entry->primary] : &map->values[entry->secondary];
    out->field[24]=value;
}

void setZoneField35(Index* map,Half i,Byte primary,Half value)
{
    Entry* entry=zoneAt10(map,i);
    Zone* out=primary ? &map->values[entry->primary] : &map->values[entry->secondary];
    out->field[35]=value;
}
}
}
