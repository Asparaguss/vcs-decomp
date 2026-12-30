#include "queues.hpp"
namespace clean_atomic {
extern "C" {
void drawQueuedEntities(DrawQueue*);
void clearMainDrawQueue(){ clearDrawQueue(&object_08c72220); }
void clearMainSavedQueue(){ clearSavedQueue(&object_08c72268); }
void drawMainEntities(){ drawQueuedEntities(&object_08be4420); }
}
}
