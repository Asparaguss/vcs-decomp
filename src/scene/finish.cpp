#include "scene_objects.hpp"
#include "../player/player.hpp"
#include "../transition/transition.hpp"
namespace clean_images {struct ModelManager;}
namespace clean_cycle_action {struct Pad;}
namespace original {struct Camera;}
namespace clean_scene {
using namespace clean_heap;
using clean_transition::Control;
using clean_images::ModelManager;
using clean_player::Entity;
using clean_player::PlayerInfo;
using clean_cycle_action::Pad;
using vcs::clean_collision::Vec;
struct ScenePad {Byte prefix[0x9a];unsigned short disabled;};
struct ScenePlayer {Byte prefix[0x48];U flags;};
struct ItemInfo {Byte prefix[0x60];int primary,secondary;};
struct Colour;
typedef char validActors[sizeof(Actor)==0x220 && sizeof(RemovedEntity)==0x4c && sizeof(ItemInfo)==0x68?1:-1];
extern "C" {
extern const char finale[7],weaponLabel[7];
extern float sceneSpeedA,sceneSpeedB;
extern Control service_08bb3bb8;
extern Byte currentPlayerIndex,sceneSwitch;
extern Colour* colourState;
extern PlayerInfo playerTable[];
extern ModelManager* modelManager;
extern original::Camera sceneCamera;
void pauseStreaming();
void resumeStreaming();
void setExtraColour(Colour*,int,int);
void clearExtraColour(Colour*,int);
void clearAllQueues();
void enableScene(int);
void unlinkSceneActor(Actor*,int);
void dispose_088e25c4(void*);
void initModelManager();
int findAnimation(ModelManager*,const char*);
void releaseAnimations(ModelManager*,int);
void detachCamera(original::Camera*);
void resetCamera(original::Camera*);
void resumeCamera(original::Camera*);
Entity* playerState();
Pad* controllerForPlayer(int);
void lockPlayer(PlayerInfo*,int);
int lowerFlag(int);
U leaveSceneTransition(Control*);
void setTransitionMode(Control*,int);
void unlockArchive();
void clearSceneInput(Pad*,int);
void requestInitialPedestrians();
void requestInitialWeapons();
void resetVehicles();
ItemInfo* itemInfo(U);
U streamFlags(int);
void requestById(int,U,const char*);
void drainStreaming(int);
void releaseStreamId(int);
void restoreItem(Entity*,U,U,int);
void releaseMissionModel(int);
void freeObject(Byte*);
void activePlayerPosition(Vec*);
void requestPedestrians(const Vec*);

}
static inline ModelManager* animations()
{
    if(!modelManager)initModelManager();
    return modelManager;
}
static inline int sceneDiff(const char* a,const char* b)
{
    while(*a){
        char x,y;
        if(lowerFlag(*a))x=*a-32;else x=*a;
        if(lowerFlag(*b))y=*b-32;else y=*b;
        ++a;
        if(x!=y)return 1;
        ++b;
    }
    if(*b)return 1;
    return 0;
}
static inline void removeIndex(Scene* self,int i)
{
    if(self->definitions->removalState[i])
        restoreReference(self->definitions->removalState[i],&self->definitions->removalState[i]);
}
extern "C" void restoreSceneItems(Scene* self)
{
    self->prepared=0;
    Entity* player=playerState();
    for(int i=0;i<self->saved;++i){
        int id=itemInfo(self->definitions->itemA[i])->primary;
        streamFlags(id);
        requestById(id,1,weaponLabel);
        if(itemInfo(self->definitions->itemA[i])->secondary!=-1)
            requestById(itemInfo(self->definitions->itemA[i])->secondary,1,weaponLabel);
    }
    drainStreaming(0);
    for(int i=0;i<self->saved;++i)
        restoreItem(player,self->definitions->itemA[i],self->definitions->itemB[i],1);
    self->saved=0;
}
extern "C" void finishScene(Scene* self)
{
    if(!self->stage)return;
    pauseStreaming();
    sceneSpeedA=self->savedA;
    sceneSpeedB=self->savedB;
    if(self->previousFlag)setExtraColour(colourState,self->prior,0);
    else clearExtraColour(colourState,0);
    for(int i=0;i<self->removals;++i){
        if(self->definitions->removalState[i]){
            removeIndex(self,i);
            self->definitions->removalState[i]->setActive(true);
        }
    }
    self->removals=0;
    self->effects=0;
    clearAllQueues();
    enableScene(1);
    self->active=0;
    self->unknown14=0;
    self->flag15=0;
    while(self->actorCount--){
        unlinkSceneActor(self->definitions->actors[self->actorCount],1);
        self->definitions->actors[self->actorCount]->release();
        delete self->definitions->actors[self->actorCount];
        self->definitions->actors[self->actorCount]=0;
    }
    self->actorCount=0;
    dispose_088e25c4(&self->bindings);
    if(self->animation){
        int id=findAnimation(animations(),self->name);
        releaseAnimations(animations(),id);
    }
    self->animation=0;
    self->definitions->uncompressed[0][0]=0;
    self->uncompressed=0;
    if(self->camera){
        detachCamera(&sceneCamera);
        resetCamera(&sceneCamera);
        resumeCamera(&sceneCamera);
    }
    self->stage=0;
    self->unknown12=0;
    Entity* player=playerState();
    PlayerInfo* info=&playerTable[currentPlayerIndex];
    reinterpret_cast<ScenePlayer*>(player)->flags|=0x80000;
    ScenePad* pad=reinterpret_cast<ScenePad*>(controllerForPlayer(0));
    pad->disabled=pad->disabled&~0x80;
    lockPlayer(info,0);
    if(sceneDiff(self->name,finale)){
        leaveSceneTransition(&service_08bb3bb8);
        setTransitionMode(&service_08bb3bb8,1);
    }
    unlockArchive();
    sceneSwitch=0;
    clearSceneInput(controllerForPlayer(0),0);
    if(self->preserve){
        requestInitialPedestrians();
        requestInitialWeapons();
        resetVehicles();
        self->preserve=0;
        Entity* player=playerState();
        for(int i=0;i<self->saved;++i){
            int id=itemInfo(self->definitions->itemA[i])->primary;
            U prior=streamFlags(id);
            requestById(id,1,0);
            drainStreaming(0);
            if(itemInfo(self->definitions->itemA[i])->secondary!=-1){
                requestById(itemInfo(self->definitions->itemA[i])->secondary,0,0);
                drainStreaming(0);
            }
            if(!(prior&1))releaseStreamId(id);
            restoreItem(player,self->definitions->itemA[i],self->definitions->itemB[i],1);
        }
        self->saved=0;
    }
    for(int i=0;i<self->objects;++i)
        releaseMissionModel(self->definitions->model[i]);
    if(self->definitions){
        restoreSceneItems(self);
        freeObject(reinterpret_cast<Byte*>(self->definitions));
        self->definitions=0;
    }
    Vec position;
    activePlayerPosition(&position);
    requestPedestrians(&position);
    drainStreaming(0);
    resumeStreaming();
}
}
