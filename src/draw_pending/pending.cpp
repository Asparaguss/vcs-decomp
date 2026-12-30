#include "../draw_queue/queues.hpp"
#include "../collision/collision_exact.hpp"
#include "../rendering/model.hpp"
namespace clean_radar {
struct Raster;
extern "C" void setRadarState(int,Raster*);
}
namespace clean_atomic {
using vcs::clean_collision::models;
using vcs::clean_collision::modelCount;
struct QueuedObject {Byte gap[0x4c];U flags;void* render;short base,model;};
struct ModelView {Byte prefix[0x10];Byte type;Byte rest[0x3a-0x11];unsigned short flags;};
typedef Entry* (*MaterialCallback)(Entry*,void*);
extern "C" {
Geometry* visitLevelMaterials(Geometry*,MaterialCallback,void*);
Entry* readFirstAlpha(Entry*,void*);
Entry* setAllAlpha(Entry*,void*);
void drawQueuedObject(QueuedObject*,int);

void drawPendingLevels()
{
    DrawNode* item=object_08c72220.finish.previous;
    while(item!=&object_08c72220.start){
        drawDefaultLevel(static_cast<Level*>(item->key.item));
        item=item->previous;
    }
}

void drawSavedLevels()
{
    SavedNode* item=object_08c72268.finish.previous;
    while(item!=&object_08c72268.start){
        visitLevelMaterials(item->key.item->geometry,setAllAlpha,reinterpret_cast<void*>(U(item->key.alpha)));
        drawDefaultLevel(item->key.item);
        item=item->previous;
    }
}

int enqueueLevel(Level* level,float order,Byte saveAlpha)
{
    if(saveAlpha){
        SavedKey key;
        key.item=level;
        key.depth=order;
        // No material leaves 255 intact. The visitor stops after the first alpha.
        Byte alpha=255;
        visitLevelMaterials(level->geometry,readFirstAlpha,&alpha);
        key.alpha=alpha;
        return insertSaved(&object_08c72268,&key)!=0;
    }
    DrawKey key;
    key.item=level;
    key.depth=order;
    return insertDraw(&object_08c72220,&key)!=0;
}

int enqueueEntity(QueuedObject* entity,float order)
{
    DrawKey key;
    key.item=entity;
    key.depth=order;
    if((entity->flags&0x2000) && insertDraw(&object_08c722c0,&key))return 1;
    return insertDraw(&object_08be4420,&key)!=0;
}

void drawQueuedEntities(DrawQueue* queue)
{
    DrawNode* item=queue->finish.previous;
    while(item!=&queue->start){
        QueuedObject* entity=static_cast<QueuedObject*>(item->key.item);
        if(entity->render){
            // Every live render object needs a resident, non-null model entry.
            int index=entity->model;
            const ModelView* model=reinterpret_cast<ModelView*>(index<modelCount?models[index]:0);
            if(model->type==1 && (model->flags&0x400))clean_radar::setRadarState(6,0);
            drawQueuedObject(entity,1);
            if(model->type==1 && (model->flags&0x400))clean_radar::setRadarState(6,reinterpret_cast<clean_radar::Raster*>(1));
        }
        item=item->previous;
    }
}

original::Model* getLevelModel(Level* level)
{
    int index=level->model;
    if(index==-1)return 0;
    return reinterpret_cast<original::Model*>(index<modelCount?models[index]:0);
}
}
}
