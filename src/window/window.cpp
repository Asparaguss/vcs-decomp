#include "window.hpp"
namespace clean_slots {
inline void discard(void* p){if(p)releaseImage(&sceneHeap,p);}

// Drain [read,end), wrapping at capacity when necessary. An empty
// window still advances the two delayed release boundaries.
extern "C" void flushWindow(World* w){
    if(w->pendingIO)return;
    if(w->read!=w->end){
        void** p=&w->entries[w->read];
        if(w->end<w->read){
            void** last=w->entries+w->capacity;
            while(p!=last){
                void* data=*p;
                discard(data);
                *p=0;
                ++p;
            }
            p=w->entries;
        }
        void** stop=w->entries+w->end;
        while(p!=stop){
            void* data=*p;
            discard(data);
            *p=0;
            ++p;
        }
    }
    w->read=w->end;
    w->end=w->next;
    w->next=w->pending;
}

// The original directory contains signed guest indices before resolution.
extern "C" void resolveObjects(World* w){
    ObjectPool* p=objectPool;
    for(int i=0;i<w->table->objects;++i){
        w->table->list[i].object=p->fromIndex(int(w->table->list[i].object));
    }
}
}
