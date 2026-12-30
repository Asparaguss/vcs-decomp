// Starts a new game and restarts one that is already loaded.
#include "start.hpp"
namespace clean_game_start {
// Services are created on first use.
static inline clean_empire::Hud* empireHud()
{
    if(!service_08bb3460)createService_08b671d4();
    return service_08bb3460;
}
static inline RadarAtlas* radar()
{
    if(!service_08bb343c)createRadarService();
    return service_08bb343c;
}
static inline Hud* hud()
{
    if(!service_08bb3438)createService_08b657e8();
    return service_08bb3438;
}
static inline World* scenes()
{
    if(!sceneManager)createService_08b65b0c();
    return sceneManager;
}

extern "C" {
int startGame(const char* dataPath)
{
    int loaded=0;
    clearLoadingProgress();
    copyTextureName(startDataPath,dataPath);
    createObjectPools();
    collisionArea=1;
    D_08bb194c=0;
    showLoadingStep(loadingTitleText,setupVariablesText,chooseSplash(),0);
    resetTransition();
    initReferences();
    initGameCamera(&captionCamera);
    attachCamera(&captionCamera,spriteCamera);
    clearHalf_08932c94();
    releaseArrays_0895d300();
    resetPartConditions();
    resetCameraCollision();
    resetCount_08b3e27c();
    clearDisplays();
    initMessages();
    clearEmpireHud(empireHud());
    resetMessageQueue();
    clearHalf_08990b50();
    clearPositionTables();
    resetState_088919fc();
    loadCoronaTextures();
    loadParticleSprites();
    resetTrafficState();
    clearTimerSlots();
    resetGenerators();
    fillPoints_088b9d3c();
    for(int i=0;i<PlayerCount;++i)leaf_089606d0(playerTable[i].state);
    writeFloat_08975d44(120.f);
    D_08bb3bdc=500.f;
    showLoadingStep(loadingTitleText,setupStreamingText,0,0);
    drainStreaming(0);
    resetVehicles();
    requestInitialPedestrians();
    drainStreaming(0);
    drainStreaming(0);
    clearRecords_08ab4b00();
    clearRecords_0897fe60();
    requestInitialWeapons();
    drainStreaming(0);
    startPoolSelection();
    showLoadingStep(loadingTitleText,setupVariablesText,0,0);
    resetRadar(radar());
    loadRadarIcons(radar());
    resetTables_08a40afc();
    showLoadingStep(loadingTitleText,setupTrafficLightsText,0,0);
    findTrafficLights();
    showLoadingStep(loadingTitleText,setupVariablesText,0,0);
    resetCounters_089c7248();
    currentPlayerIndex=0;
    loadShadowTextures();
    loadMarkerTextures();
    initSkidmarks();
    clearRecords_089cf18c();
    clearRecords_0882766c();
    collectPlacedObjects(&storage_08c65bb0);
    showLoadingStep(loadingTitleText,loadScriptsText,0,0);
    resetGameClock(1000);
    clearStatistics();
    resetState_0896ce30();
    if(!escapeStreamLock){
        loaded=prepareScripts(loadSaveOnStart);
        loadSaveOnStart=0;
    }
    fillZoneModels();
    showLoadingStep(loadingTitleText,setupVariablesText,0,0);
    clearRecords_089edee8();
    registerModels_0896fd74();
    registerModels_0895ca94();
    clearHalf_08a35524();
    loadLeafTextures();
    loadCloudTextures();
    resetState_088abc44();
    clearRecords_0893f9b8();
    resetRecords_08a8606c();
    forward_0886a6b4();
    showLoadingStep(loadingTitleText,positionObjectsText,0,0);
    showLoadingStep(loadingTitleText,vehiclePathsText,0,0);
    createFakePlanes();
    forward_0897f7fc();
    clearByte_08990b60();
    showLoadingStep(loadingTitleText,startScriptText,chooseSplash(),0);
    if(!escapeStreamLock){
        startMainScript();
        showLoadingStep(loadingTitleText,processScriptsText,0,0);
        processScripts();
        showLoadingStep(loadingTitleText,processCameraText,0,0);
        processCamera(&captionCamera);
        showLoadingStep(loadingTitleText,cameraSceneText,0,0);
        enterArea(&captionCamera.position);
    }
    showLoadingStep(loadingTitleText,loadSceneText,0,0);
    D_08bb3c10=collisionArea;
    clearSceneInput(controllerForPlayer(0),1);
    clearSceneInput(controllerForPlayer(1),1);
    setTransitionMode(&service_08bb3bb8,1);
    return loaded;
}

int restartGame(Byte fromSave)
{
    resetGameClock(1000);
    int loaded=0;
    resetTransition();
    initGameCamera(&captionCamera);
    attachCamera(&captionCamera,spriteCamera);
    clearHalf_08932c94();
    resetPartConditions();
    clearDisplays();
    initMessages();
    clearEmpireHud(empireHud());
    clearPositionTables();
    D_08bb3e44=0;
    resetHudAfterLoad(hud());
    resetRadar(radar());
    resetTrafficCounts();
    writeFloat_08975d44(120.f);
    D_08bb3bdc=500.f;
    resetSceneObjects(scenes());
    empty_08ad3598(0);
    empty_08ad35a0(1);
    empty_08ad35a0(2);
    drainStreaming(0);
    D_08bb194c=0;
    clearRecords_0897fe60();
    resetTables_08a40afc();
    resetCounters_089c7248();
    for(short i=0;i<PlayerCount;++i)leaf_089606d0(playerTable[i].state);
    currentPlayerIndex=0;
    clearRecords_089cf18c();
    clearRecords_0882766c();
    if(!escapeStreamLock)clearStatistics();
    collectPlacedObjects(&storage_08c65bb0);
    if(!escapeStreamLock)loaded=prepareScripts(fromSave);
    fillZoneModels();
    resetGameTimer();
    resetGenerators();
    clearRecords_089edee8();
    registerModels_0895ca94();
    clearHalf_08a35524();
    clearTimerSlots();
    if(!fromSave)resetState_0896ce30();
    resetState_088abc44();
    clearRecords_0893f9b8();
    resetRecords_08a8606c();
    releaseArrays_0895d300();
    resetParticleRecords();
    registerModels_0896fd74();
    createFakePlanes();
    empty_08ab043c();
    clearSceneInput(controllerForPlayer(0),1);
    clearSceneInput(controllerForPlayer(1),1);
    return loaded;
}
}
}
