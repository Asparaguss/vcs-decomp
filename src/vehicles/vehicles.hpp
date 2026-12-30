#ifndef VCS_ARCHIVE_VEHICLE_HPP
#define VCS_ARCHIVE_VEHICLE_HPP
#include "../pressure/pressure.hpp"
namespace clean_admission {
using vcs::archive::Manager;
using vcs::archive::Link;
using vcs::archive::Entry;
using vcs::archive::Byte;
using vcs::archive::U;
using vcs::archive::entryAt;
using vcs::archive::requestImage;
using vcs::archive::releasePriority;
using vcs::archive::releaseTexturePriority;
using vcs::archive::imageReady;
using vcs::archive::releaseArchiveImage;
using vcs::clean_collision::modelCount;
struct Model : clean_pressure::Model {
    Byte extraFields[0x24a];
    short parameter;
    Byte extra;
    signed char variant,areas;
};
struct ZoneModels {int vehicle,ped,alt,other[4];};
struct PedSet {int ids[16];};
typedef char validLayout[sizeof(Manager)==0xbc && sizeof(Entry)==20 && sizeof(ZoneModels)==28 && sizeof(PedSet)==64 ? 1 : -1];
extern "C" {
extern PedSet* zonePeds;
extern ZoneModels zoneModels[];
extern const char basePedLabel,baseAltLabel;
void setVehicleVariant(int,int,int);
void clearZone(Manager*);
int rotateVehicle(Manager*);
int emptyVehicleSlot(Manager*);
int admitVehicle(Manager*,int);
}
}
#endif
