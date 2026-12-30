#ifndef VCS_RADAR_LINKS_HPP
#define VCS_RADAR_LINKS_HPP
#include "../memory/allocator.hpp"
namespace clean_links {
using clean_heap::Byte;
using clean_heap::U;
struct RadarLink {int kind,handle;Byte prefix[0x14];signed char flags;Byte pad[8];Byte marker;Byte tail[10];};
struct RadarData {Byte prefix[0x274];RadarLink link[75];};
union Radar {int words[(0x274+75*48)/4];RadarData data;};
typedef char validLayout[sizeof(RadarLink)==48 && sizeof(RadarData)==0x274+75*48 ? 1 : -1];
extern "C" void clearRadarLinks(Radar*,int,int);
}
#endif
