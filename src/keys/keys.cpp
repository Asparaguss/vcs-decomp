#include "../text/types.hpp"
#include "../buckets/types.hpp"
namespace clean_heap {
extern "C" {
void* allocateImage(Heap*,U);
void* copyImage(void*,const void*,U);
}
}
namespace clean_text {
using namespace clean_heap;
static inline U textCapacity(U required){return (required+32)&~31u;}
extern "C" {
extern char emptyText;
Text* joinText(Text* out,const char* first,U firstCount,const char* last,U lastCount)
{
    U n=firstCount+lastCount;
    out->count=n;
    if(n==0){
        out->data=&emptyText;
    }else{
        out->data=static_cast<char*>(allocateImage(&mainHeap,textCapacity(n+1)));
        copyImage(out->data,first,firstCount);
        copyImage(out->data+firstCount,last,lastCount);
        out->data[out->count]=0;
    }
    return out;
}
}
}
namespace clean_buckets {
using namespace clean_heap;
static inline U bucketIndex(const Set* self,const U& key)
{
    return key%self->nodes.size();
}
extern "C" {
Node* nextBucket(const Cursor* current)
{
    Set* set=current->set;
    U index=bucketIndex(set,current->node->key);
    U count=set->nodes.size();
    Node* p=0;
    Buckets* buckets=&set->nodes;
    while(!p && ++index<count)p=buckets->first[index];
    return p;
}
}
}

