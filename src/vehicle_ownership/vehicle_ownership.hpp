#pragma once
#include "../vehicle_model/vehicle_model.hpp"
#include "../frame_index/parts.hpp"
struct Transform;
namespace clean_images {struct ModelManager; extern "C" {extern ModelManager* modelManager;void initModelManager();}}
namespace clean_vehicle {
using clean_images::ModelManager;
using clean_images::modelManager;
using clean_images::initModelManager;
using clean_atomic::cloneLevel;
using clean_atomic::reserveArray;
using clean_frame::ColorSelection;
extern "C" {
extern const char noAnimation[5],noVehicleAnimation[5],policeLabel[8];
extern ColorSelection* modelColors;
void detachVehicleParts(VehicleModel*);
void* releaseGeometry(void*,int);
void releaseClumpGeometry(Object*);
void retainClumpInstances(Object*);
void resetModelTexture(Model*);
void releaseModelIndex(void*,int);
int compareMotionText(const char*,const char*);
int compareLabelKey(const char*,const char*);
U stringBytes(const char*);
char* copyTextureName(char*,const char*);
int findAnimation(ModelManager*,const char*);
void freeArray(Byte*);
Object* attachAnimationTree(Model*);
int chooseFirstPart(VehicleModel*);
int chooseSecondPart(VehicleModel*);
RenderFrame* newFrame();
RenderFrame* transformFrame(RenderFrame*,const Transform*,int);
RenderFrame* attachFrame(RenderFrame*,RenderFrame*);
RenderFrame* findClumpFrame(Object*,U);
void releaseClumpModel(ClumpModel*);
short readShort_089452f4(const short*);
}
static inline ModelManager* animations(){
    if(!modelManager)initModelManager();
    return modelManager;
}
}
