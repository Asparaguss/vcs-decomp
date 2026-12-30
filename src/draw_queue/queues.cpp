#include "queues.hpp"
namespace clean_atomic {
extern "C" {
extern U drawIndex;
extern DrawCallback drawTable[];
void registerLevelDraw(DrawCallback render)
{
    drawTable[drawIndex++]=render;
}

void createDrawQueue(DrawQueue* queue,U count)
{
    queue->pool=static_cast<DrawNode*>(reserveArray(sizeof(DrawNode)*count));
    queue->start.next=&queue->finish;
    queue->finish.previous=&queue->start;
    queue->available.next=&queue->end;
    queue->end.previous=&queue->available;
    while(count--)linkDraw(&queue->available,&queue->pool[count]);
}

void createSavedQueue(SavedQueue* queue,U count)
{
    queue->pool=static_cast<SavedNode*>(reserveArray(sizeof(SavedNode)*count));
    queue->start.next=&queue->finish;
    queue->finish.previous=&queue->start;
    queue->available.next=&queue->end;
    queue->end.previous=&queue->available;
    while(count--)linkSaved(&queue->available,&queue->pool[count]);
}

void clearDrawQueue(DrawQueue* queue)
{
    while(queue->start.next!=&queue->finish)recycleDraw(queue,queue->start.next);
}

void clearSavedQueue(SavedQueue* queue)
{
    while(queue->start.next!=&queue->finish)recycleSaved(queue,queue->start.next);
}

DrawNode* insertDraw(DrawQueue* queue,const DrawKey* entry)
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
        unlinkDraw(slot);
        linkDraw(place->previous,slot);
        return slot;
    }
    return 0;
}

SavedNode* insertSaved(SavedQueue* queue,const SavedKey* entry)
{
    SavedNode* place=queue->start.next;
    while(place!=&queue->finish){
        Byte reached=!(place->key.depth<entry->depth);
        if(reached)break;
        place=place->next;
    }
    SavedNode* slot=queue->available.next;
    if(slot!=&queue->end){
        slot->key=*entry;
        unlinkSaved(slot);
        linkSaved(place->previous,slot);
        return slot;
    }
    return 0;
}

void recycleDraw(DrawQueue* queue,DrawNode* entry)
{
    unlinkDraw(entry);
    linkDraw(&queue->available,entry);
}

void recycleSaved(SavedQueue* queue,SavedNode* entry)
{
    unlinkSaved(entry);
    linkSaved(&queue->available,entry);
}

void linkDraw(DrawNode* before,DrawNode* entry)
{
    entry->next=before->next;
    before->next->previous=entry;
    entry->previous=before;
    before->next=entry;
}

void linkSaved(SavedNode* before,SavedNode* entry)
{
    entry->next=before->next;
    before->next->previous=entry;
    entry->previous=before;
    before->next=entry;
}

void unlinkDraw(DrawNode* entry)
{
    entry->next->previous=entry->previous;
    entry->previous->next=entry->next;
}

void unlinkSaved(SavedNode* entry)
{
    entry->next->previous=entry->previous;
    entry->previous->next=entry->next;
}
}
}
