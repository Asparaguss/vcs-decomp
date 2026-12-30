#ifndef VCS_ARCHIVE_TRAFFIC_HPP
#define VCS_ARCHIVE_TRAFFIC_HPP
#include "../vehicles/vehicles.hpp"
namespace clean_traffic {
using vcs::archive::Manager;
using vcs::archive::Byte;
using vcs::archive::U;
using vcs::archive::Vec;
using vcs::archive::requestImage;
using vcs::archive::releasePriority;
using vcs::archive::imageReady;
using vcs::clean_collision::ZoneMap;
using vcs::clean_collision::collisionArea;
using vcs::clean_collision::collisionZones;
using clean_admission::Model;
using clean_pressure::modelCount;
using clean_pressure::Wanted;
using clean_pressure::Player;
using clean_pressure::playerState;
struct Zone {unsigned short field[36];};
typedef char validLayout[sizeof(Manager)==0xbc && sizeof(Zone)==72 && sizeof(Vec)==16 ? 1 : -1];
extern "C" {
extern Byte escapeStreamLock;
extern short D_08bb41b0;
extern int viceBlock,viceIndex,vehicleTimer;
extern int* vehicleGroupCounts;
extern int vehicleScores[];
extern const char policeBikeLabel,bikeCopLabel,enforcerLabel,swatLabel,
    fbiCarLabel,fbiPedLabel,rhinoLabel,barracksLabel,armyPedLabel,
    policeHeliLabel,viceLabel,ambientVehicleLabel;
void activePlayerPosition(Vec*);
void readZone(const ZoneMap*,const Vec*,Zone*);
int chooseVehicle(int);
int swatRequired(Wanted*);
int fbiRequired(Wanted*);
int armyRequired(Wanted*);
int policeHelis(Wanted*);
int viceRequired(Wanted*);
void scheduleVehicles(Manager*);
}
}
#endif
