#include "scene_objects.hpp"
#include "../camera_core/view.hpp"
#include "../frame/frame.hpp"
namespace clean_scene {
using clean_actions::Point;
using vcs::archive::ModelObject;
using original::Camera;
using clean_player::Entity;
using clean_player::PlayerInfo;
using clean_player::playerState;
using clean_player::playerTable;
using clean_player::currentPlayerIndex;
using ::frameIndex;
struct ScenePlayer {Byte prefix[0x48];U flags;};
extern "C" {
extern Camera sceneCamera;
extern void* service_08bb3438;
FrameTree* firstLevelTree(ModelObject*);
float readFloat_08a1c768(const float*);
void setCameraOffset(Camera*,const Point*);
void startScriptView(Camera*,int);
void startCameraPlayback(Camera*);
void createService_08b657e8();
void prepareCameraAudio(void*,int,int,int,int);
U slotScript(Camera*);
void finishScript(Camera*);
void lockPlayer(PlayerInfo*,int);
}
static inline void* cameraAudio()
{
    if(!service_08bb3438)createService_08b657e8();
    return service_08bb3438;
}
extern "C" void attachSceneActor(Scene*,Actor* actor,Actor* anchor,int id)
{
    int index=frameIndex(firstLevelTree(static_cast<ModelObject*>(anchor->instance)),id);
    actor->anchor=anchor;
    actor->anchorIndex=index;
}
extern "C" bool sceneFinished(Scene* self)
{
    if(self->camera)return readFloat_08a1c768(reinterpret_cast<const float*>(&sceneCamera))==1.0f;
    return true;
}
extern "C" U sceneClock(Scene* self)
{
    return U(self->time*1000.0f);
}
extern "C" void startSceneCamera(Scene* self)
{
    self->playing=1;
    if(self->camera){
        setCameraOffset(&sceneCamera,reinterpret_cast<Point*>(&self->offset));
        startScriptView(&sceneCamera,2);
        startCameraPlayback(&sceneCamera);
        prepareCameraAudio(cameraAudio(),0,1,0,1);
    }
}
extern "C" void finishSceneCamera(Scene* self)
{
    if(self->camera){
        self->time=slotScript(&sceneCamera)/1000.0f;
        finishScript(&sceneCamera);
    }
    Entity* player=playerState();
    PlayerInfo* info=&playerTable[currentPlayerIndex];
    reinterpret_cast<ScenePlayer*>(player)->flags|=0x80000;
    lockPlayer(info,0);
}
}
