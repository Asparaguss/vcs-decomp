#include "../../src/actions_core/actions.hpp"
using namespace clean_actions;

struct CameraView { Byte prefix[0x800]; U field; };
extern "C" void updateCameraView(original::Camera*);

#define REGISTER_OBSERVER(slot) do { if(*(slot)) addActorReference(*(slot),slot); } while(0)
#define OBSERVE(who) do { \
    if(actionTable->observed) removeActorReference(actionTable->observed,&actionTable->observed); \
    actionTable->observed=who; \
    if(actionTable->observed) REGISTER_OBSERVER(&actionTable->observed); \
} while(0)

extern "C" void clearObservedActor(State* self, Actor* who) {
    if(actionTable->observed!=who)return;
    int code=self->code();
    if(!(actionTable->rules+code)->has(2)){
        if(reinterpret_cast<CameraView&>(original::sceneCamera).field==2){
            updateCameraView(&original::sceneCamera);
            OBSERVE(0);
        }
    }
}
