#ifndef VCS_DISTANCE_DRAW_CLIENTS_HPP
#define VCS_DISTANCE_DRAW_CLIENTS_HPP
#include "../draw_queue/queues.hpp"

namespace clean_atomic {
extern "C" {
void createDistanceDrawQueue(DrawQueue* queue,U count);
void clearDistanceDrawQueue(DrawQueue* queue);
DrawNode* insertDistanceDraw(DrawQueue* queue,const DrawKey* entry);
void recycleDistanceDraw(DrawQueue* queue,DrawNode* entry);
void linkDraw_08b6e71c(DrawNode* before,DrawNode* entry);
void unlinkDraw_08b6e734(DrawNode* entry);
}
}
#endif
