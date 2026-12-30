#include "types.hpp"
namespace clean_queue {
static inline bool empty(U index){return index==0;}
static inline bool present(Entry* base,Entry* p){return base!=p;}
static inline int bucket(Index key){return key%10;}
static inline Entry* follow(Entry* base,U index){return base+index;}
static inline Index indexOf(Entry* base,Entry* p){return p-base;}

static inline Entry* firstOf(Queue* q,int i,Entry* base){return base+q->head[i];}
extern "C" {
Entry* lastEntry(Entry* p,Entry* base)
{
    if(empty(p->next))return p;
    return lastEntry(follow(base,p->next),base);
}
Queue* initQueue(Queue* q)
{
    fillBytes(q,0,sizeof(Queue));
    return q;
}
void insertEntry(Queue* q,Entry* p,Entry* base)
{
    int slot=bucket(p->key);
    if(!empty(q->head[slot]))
        p->next=indexOf(base,follow(base,q->head[slot]));
    q->head[slot]=indexOf(base,p);
}
bool findEntry(Queue* q,Index key,Entry* base,Entry** out,Entry** previous,int* slot)
{
    *slot=bucket(key);
    *previous=0;
    if(empty(q->head[*slot]))return false;
    *out=firstOf(q,*slot,base);
    while(present(base,*out)){
        if((*out)->key==key)return true;
        *previous=*out;
        *out=follow(base,(*out)->next);
    }
    return false;
}
void releaseQueue(Queue* q,Entry* base)
{
    int i=0;
    do{
        if(!empty(q->head[i])){
            Entry* p=follow(base,q->head[i]);
            Entry* last=lastEntry(p,base);
            last->next=base->next;
            base->next=indexOf(base,p);
            q->head[i]=0;
        }
    }while(++i<10);
}
}
}
