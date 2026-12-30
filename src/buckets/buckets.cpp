#include "types.hpp"
namespace clean_buckets {
extern "C" {
extern char outOfMemory[15],bufferError[13];
extern void (*retryHandler)();
// The stock logger is a zero-returning stub. Its callers still pass a string.
U allocationMessage(const char*);
void exitRuntime(int);
void abortRuntime();
void* retryAllocation(U bytes)
{
    void (*retry)();
    void* p;
    for(;;){
        retry=retryHandler;
        if(!retry){
            allocationMessage(outOfMemory);
            exitRuntime(1);
        }
        retry();
        p=allocateBytes(bytes);
        if(p)break;
    }
    return p;
}
void invalidBuffer()
{
    allocationMessage(bufferError);
    abortRuntime();
}

void clearList(List* list)
{
    Link* p=list->sentinel->next;
    while(p!=list->sentinel){
        Link* old=p;
        p=p->next;
        if(old)releaseBytes(reinterpret_cast<Byte*>(old));
    }
    list->sentinel->next=list->sentinel;
    list->sentinel->previous=list->sentinel;
}
}
static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline void* reserveStorage(U bytes)
{
    return bytes?getBytes(bytes):0;
}
static inline void freeNode(Node* p)
{
    if(p)releaseBytes(reinterpret_cast<Byte*>(p));
}
extern "C" {
void initBuffer(Buffer* self,U n)
{
    if(n){
        self->first=static_cast<Byte*>(reserveStorage(n));
        self->end=self->first;
        self->limit=self->first+n;
    }else invalidBuffer();
}

void eraseNode(Set* self,const Cursor* where)
{
    Node* target=where->node;
    if(target){
        U bucket=target->key%self->nodes.size();
        Node* current=self->nodes.first[bucket];
        if(current==target){
            self->nodes.first[bucket]=current->next;
            freeNode(current);
            --self->count;
        }else{
            Node* next=current->next;
            while(next){
                if(current->next==target){
                    current->next=next->next;
                    freeNode(next);
                    --self->count;
                    break;
                }
                current=current->next;
                next=current->next;
            }
        }
    }
}

void clearBuckets(Set* self)
{
    for(U i=0;i<self->nodes.size();++i){
        Node* current=self->nodes.first[i];
        while(current){
            Node* next=current->next;
            freeNode(current);
            current=next;
        }
        self->nodes.first[i]=0;
    }
    self->count=0;
}

}
}
