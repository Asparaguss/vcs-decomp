#include "../cost_queue/types.hpp"
namespace clean_queue {
struct Service;
struct QueuePair {
    Entry* base;
    Queue first,second;
    Service* service;
    Entry* current;
};
typedef char QueuePairSize[sizeof(QueuePair)==52?1:-1];
extern "C" Queue* initQueue(Queue*);
extern "C" QueuePair* startQueuePair(QueuePair* self,Entry* const* source,Service* service) {
    self->base=*source;
    initQueue(&self->first);
    initQueue(&self->second);
    self->service=service;
    self->current=0;
    return self;
}
}
