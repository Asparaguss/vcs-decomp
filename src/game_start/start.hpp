#ifndef GAME_START_HPP
#define GAME_START_HPP
// The same type as in collision/collision_exact.hpp.
namespace vcs { namespace clean_collision {struct Vec {float x,y,z,pad;};} }
namespace clean_empire {struct Hud;}
namespace clean_radar_icons {struct RadarAtlas;}
namespace clean_textured_controls {struct Hud;}
// The same type as in transition/transition.hpp.
namespace clean_transition {typedef unsigned U;struct Control {U opaque;};}
namespace clean_slots {struct World;}
namespace clean_cycle_action {struct Pad;}
namespace clean_game_start {
typedef unsigned char Byte;
using clean_slots::World;
using clean_cycle_action::Pad;
using clean_transition::Control;
using vcs::clean_collision::Vec;
using clean_radar_icons::RadarAtlas;
using clean_textured_controls::Hud;
struct SpriteCamera;
enum { PlayerCount=1 };
struct Player {Byte state[0x160];};
struct Camera {Byte head[0x30];Vec position;Byte rest[0xb60-0x40];};
// State zero marks a free record.
struct PlacedObject {Vec position;void* labels[6];unsigned time;void* object;unsigned state;Byte rest[12];};
// Records below the second count are claimed. Sixty records fill the space up to the next object.
struct PlacedObjects {int count,claimed;Byte pad[8];PlacedObject items[60];};
typedef char StartSizes[sizeof(Camera)==0xb60 && sizeof(PlacedObject)==64 && sizeof(PlacedObjects)==0xf10?1:-1];
extern "C" {
extern const char loadingTitleText[17]; // Loading the Game
extern const char setupVariablesText[21]; // Setup game variables
extern const char setupStreamingText[16]; // Setup streaming
extern const char setupTrafficLightsText[21]; // Setup traffic lights
extern const char loadScriptsText[13]; // Load scripts
extern const char positionObjectsText[25]; // Position dynamic objects
extern const char vehiclePathsText[25]; // Initialise vehicle paths
extern const char startScriptText[13]; // Start script
extern const char processScriptsText[21]; // CTheScripts::Process
extern const char processCameraText[18]; // TheCamera.Process
extern const char cameraSceneText[47]; // CStreaming::LoadScene(TheCamera.GetPosition())
extern const char loadSceneText[11]; // Load scene
extern char startDataPath[32];
extern Camera captionCamera;
extern SpriteCamera* spriteCamera;
extern Player playerTable[];
extern PlacedObjects storage_08c65bb0;
extern clean_empire::Hud* service_08bb3460;
extern RadarAtlas* service_08bb343c;
extern Hud* service_08bb3438;
extern World* sceneManager;
extern Control service_08bb3bb8;
extern int collisionArea,D_08bb3c10;
extern unsigned D_08bb194c;
extern float D_08bb3bdc;
extern Byte currentPlayerIndex,escapeStreamLock,loadSaveOnStart,D_08bb3e44;
void createService_08b671d4();
void createRadarService();
void createService_08b657e8();
void createService_08b65b0c();
char* copyTextureName(char*,const char*);
const char* chooseSplash();
// The step text is ignored. The flag selects the divisor of the progress bar.
void showLoadingStep(const char* title,const char* step,const char* splash,Byte shortProgress);
void clearLoadingProgress();
void createObjectPools();
void resetTransition();
void initReferences();
void initGameCamera(Camera*);
void attachCamera(Camera*,SpriteCamera*);
void clearHalf_08932c94();
void releaseArrays_0895d300();
void resetPartConditions();
void resetCameraCollision();
void resetCount_08b3e27c();
void clearDisplays();
void initMessages();
void clearEmpireHud(clean_empire::Hud*);
void resetMessageQueue();
void clearHalf_08990b50();
void clearPositionTables();
void resetState_088919fc();
void loadCoronaTextures();
void loadParticleSprites();
void resetTrafficState();
void clearTimerSlots();
void resetGenerators();
void fillPoints_088b9d3c();
void leaf_089606d0(Byte*);
void writeFloat_08975d44(float);
void drainStreaming(int);
void resetVehicles();
void requestInitialPedestrians();
void clearRecords_08ab4b00();
void clearRecords_0897fe60();
void requestInitialWeapons();
void startPoolSelection();
void resetRadar(RadarAtlas*);
void loadRadarIcons(RadarAtlas*);
void resetTables_08a40afc();
void findTrafficLights();
void resetCounters_089c7248();
void loadShadowTextures();
void loadMarkerTextures();
void initSkidmarks();
void clearRecords_089cf18c();
void clearRecords_0882766c();
void collectPlacedObjects(PlacedObjects*);
void resetGameClock(int);
void clearStatistics();
void resetState_0896ce30();
int prepareScripts(Byte);
void fillZoneModels();
void clearRecords_089edee8();
void registerModels_0896fd74();
void registerModels_0895ca94();
void clearHalf_08a35524();
void loadLeafTextures();
void loadCloudTextures();
void resetState_088abc44();
void clearRecords_0893f9b8();
void resetRecords_08a8606c();
// These two, and the empty routines below, ignore their arguments. Accepted sources declare other lists.
void forward_0886a6b4();
void createFakePlanes();
void forward_0897f7fc();
void clearByte_08990b60();
void startMainScript();
void processScripts();
void processCamera(Camera*);
void enterArea(const Vec*);
void setTransitionMode(Control*,int);
Pad* controllerForPlayer(int);
void clearSceneInput(Pad*,int);
void resetHudAfterLoad(Hud*);
void resetTrafficCounts();
void resetSceneObjects(World*);
void empty_08ad3598(int);
void empty_08ad35a0(int);
void empty_08ab043c();
void resetGameTimer();
void resetParticleRecords();
}
}
#endif
