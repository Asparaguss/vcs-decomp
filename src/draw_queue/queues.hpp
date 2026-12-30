#ifndef VCS_CLEAN_DRAW_QUEUE_HPP
#define VCS_CLEAN_DRAW_QUEUE_HPP
#include "../atomic_level/level.hpp"
namespace clean_atomic {
typedef Level* (*DrawCallback)(Level*);
struct DrawKey {void* item;float depth;};
struct SavedKey {Level* item;float depth;Byte alpha;};
template<class T> struct DrawNodeT {T key;DrawNodeT* previous;DrawNodeT* next;};
typedef DrawNodeT<DrawKey> DrawNode;
typedef DrawNodeT<SavedKey> SavedNode;
struct DrawQueue {
    DrawNode start,finish,available,end;
    DrawNode* pool;
};
struct SavedQueue {
    SavedNode start,finish,available,end;
    SavedNode* pool;
};
typedef char validDrawPool[sizeof(DrawNode)==16 && sizeof(DrawQueue)==68 &&
                           sizeof(SavedNode)==20 && sizeof(SavedQueue)==84?1:-1];
extern "C" {
extern DrawQueue object_08c72220,object_08be4420,object_08c722c0;
extern SavedQueue object_08c72268;
void registerLevelDraw(DrawCallback render);
void createDrawQueue(DrawQueue* queue,U count);
void createSavedQueue(SavedQueue* queue,U count);
void clearDrawQueue(DrawQueue* queue);
void clearSavedQueue(SavedQueue* queue);
DrawNode* insertDraw(DrawQueue* queue,const DrawKey* entry);
SavedNode* insertSaved(SavedQueue* queue,const SavedKey* entry);
void recycleDraw(DrawQueue* queue,DrawNode* entry);
void recycleSaved(SavedQueue* queue,SavedNode* entry);
void linkDraw(DrawNode* before,DrawNode* entry);
void linkSaved(SavedNode* before,SavedNode* entry);
void unlinkDraw(DrawNode* entry);
void unlinkSaved(SavedNode* entry);
}
}
#endif
