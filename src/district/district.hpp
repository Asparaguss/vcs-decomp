#ifndef VCS_ARCHIVE_DISTRICT_HPP
#define VCS_ARCHIVE_DISTRICT_HPP
#include "../traffic/traffic.hpp"
#include "../slots/slots.hpp"
namespace clean_district {
using vcs::archive::Manager;
using vcs::archive::U;
using vcs::archive::Byte;
using vcs::archive::Vec;
using vcs::archive::countLinks;
using vcs::archive::requestImage;
using vcs::archive::schedulePeds;
using vcs::archive::processImages;
using vcs::archive::cancelUnprotected;
using clean_pressure::Entity;
using clean_pressure::Item;
using clean_pressure::sceneManager;
using clean_pressure::initSceneManager;
using clean_traffic::Zone;
using clean_traffic::activePlayerPosition;
using clean_traffic::readZone;
using clean_traffic::chooseVehicle;
using clean_traffic::scheduleVehicles;
using clean_traffic::escapeStreamLock;
using clean_slots::World;
using clean_slots::cellIdle;
using clean_player::playerTable;
using vcs::clean_collision::ZoneMap;
using vcs::clean_collision::collisionArea;
using vcs::clean_collision::collisionZones;
using vcs::clean_collision::focusCollisionBanks;
using vcs::clean_collision::registerCleanup;
struct Cell {Item* heads[14];};
struct Service {Byte pad[19],blocked;};
struct Area;
struct Collision;
struct Cleanup {U fields[2];};
typedef char validLayout[sizeof(Entity)==0x60 && sizeof(Manager)==0xbc && sizeof(Cell)==56 ? 1 : -1];
extern "C" {
extern Cell* entityGrid;
extern Service* service_08bb345c;
extern Collision* service_08bb3440;
extern int pedDelay;
extern U areaServiceReady,D_08bb194c;
extern bool streamBlock;
extern Area areaService;
extern Cleanup areaCleanup;
extern const char zoneVehicleLabel;
void createService_08b66dbc();
void createService_08b65a54();
int detectArea(const ZoneMap*,const Vec*);
void updateSceneArea(World*,const Vec*);
void applyCollisionArea(Collision*);
void refreshAreaModels();
void prepareVehicles(const Vec*);
void updatePlayerBanks(const Vec*);
void initAreaService(Area*);
void writeByte_0882e9ac(Area*,int);
int chooseGroup(Zone*);
void clearEntityList(Manager*,Item**);
void clearEntityGrid(Manager*);
void requestZoneVehicle(Manager*,const Vec*);
void enterArchiveArea(Manager*,const Vec*);
void requestPedSet(Manager*);
void requestAmbient(Manager*);
}
}
#endif
