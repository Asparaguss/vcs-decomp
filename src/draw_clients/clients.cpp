#include "clients.hpp"

namespace clean_atomic {
extern "C" {

// 08b6e538
void createDistanceDrawQueue(DrawQueue* queue,U count)
{
    queue->pool=static_cast<DrawNode*>(reserveArray(sizeof(DrawNode)*count));
    queue->start.next=&queue->finish;
    queue->finish.previous=&queue->start;
    queue->available.next=&queue->end;
    queue->end.previous=&queue->available;
    while(count--)linkDraw_08b6e71c(&queue->available,&queue->pool[count]);
}

// 08b6e5d8
void clearDistanceDrawQueue(DrawQueue* queue)
{
    while(queue->start.next!=&queue->finish)recycleDistanceDraw(queue,queue->start.next);
}

// 08b6e628
DrawNode* insertDistanceDraw(DrawQueue* queue,const DrawKey* entry)
{
    DrawNode* place=queue->start.next;
    while(place!=&queue->finish){
        // The guest exits on a false ordered less-than, including unordered keys.
        Byte reached=!(place->key.depth<entry->depth);
        if(reached)break;
        place=place->next;
    }
    DrawNode* slot=queue->available.next;
    if(slot!=&queue->end){
        slot->key=*entry;
        unlinkDraw_08b6e734(slot);
        linkDraw_08b6e71c(place->previous,slot);
        return slot;
    }
    return 0;
}

// 08b6e6dc
void recycleDistanceDraw(DrawQueue* queue,DrawNode* entry)
{
    unlinkDraw_08b6e734(entry);
    linkDraw_08b6e71c(&queue->available,entry);
}
}
}
