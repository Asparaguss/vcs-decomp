#ifndef VCS_WINDOW_CLIENTS_HPP
#define VCS_WINDOW_CLIENTS_HPP
#include "vehicle.hpp"
#include "../label_service/bank.hpp"
namespace clean_clients {
typedef unsigned U;
struct Vec {float x,y,z,w;};
struct Camera {Vec matrix[3],position;};
struct Mode {U pad[7];int value;};
struct Zone;
struct District {Zone* first;Zone* second;unsigned short timer;};
struct Ped {Byte pad[0x480];Vehicle* vehicle;};
struct Player {Ped* actor;Byte toCash[0xac-4];U cash;Byte rest[352-0xb0];};
struct Model {Byte pad[0x158];char key[8];};
struct VehicleDisplay {Vehicle* current;};
typedef LabelService Text;
struct Client;
typedef char validLayout[sizeof(District)==12 && sizeof(Player)==352 && sizeof(Text)==0x994 ? 1 : -1];
extern "C" {
extern Camera sceneCamera;
extern Mode* service_08bb345c;
extern U* service_08bb3438;
extern int collisionArea;
extern Byte currentPlayerIndex;
extern Player playerTable[];
extern int modelCount;
extern Model** models;
extern Text* labelService;
extern District district;
extern VehicleDisplay transport;
extern Client client_08bf9ae0,client_08c72308;
void createService_08b66dbc();
void createService_08b657e8();
U readWord_089babbc(const U*);
void writeWord_089bb278(U*,U);
void writeWord_089bb260(U*,U);
U zoneName(Zone*);
int isInVehicle(Ped*);
void* reserveObject(U);
Text* initLabelService(Text*);
const unsigned short* resolveLabel(Text*,const char*);
void clearClient_08aa3900(Client*);
void clearClient_0893a860(Client*);
void updateClient_08aa3b90(Client*);
void updateClient_0893a8a0(Client*);
void* initialize_089534ac(void*);
void* initialize_08953700(void*);
void clearWord_08953728(VehicleDisplay*);
void updateDistrict(District*);
void initDistrict(District*);
void showDistrict(District*);
void trackVehicle(VehicleDisplay*);
void showVehicle(VehicleDisplay*);
void clearDisplays();
void updateDisplays();
void initializeDisplays();
void sectorCentre(Vec*,float,float);
}
}
#endif
