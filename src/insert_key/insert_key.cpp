#include "../buckets/types.hpp"
namespace clean_buckets {
struct Result {
    Cursor cursor;
    bool added;
};
extern "C" void* retryAllocation(U);


static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline bool equalKey(const U& key,const U& other){return key==other;}

static inline void* getCount(U count,U width)
{
    return count?getBytes(count*width):0;
}
static inline void putEntry(Result* r,Node* node,const Cursor& p,const bool& ok)
{
    r->cursor.node=node;
    Set* set=p.set;
    r->added=ok;
    r->cursor.set=set;
}
extern "C" void insertKey(Set* self,Result* result,const U* key)
{
    U n=*key%self->nodes.size();
    Node* head=self->nodes.first[n];
    for(Node* p=head;p;p=p->next){
        if(equalKey(p->key,*key)){
            Cursor found;
            found.node=p;
            found.set=self;
            const bool inserted=false;
            putEntry(result,p,found,inserted);
            return;
        }
    }
    Node* fresh=static_cast<Node*>(getCount(1,sizeof(Node)));
    fresh->next=0;
    U* ptr=&fresh->key;
    if(ptr)*ptr=*key;
    fresh->next=head;
    self->nodes.first[n]=fresh;
    Cursor created;
    U count=self->count;
    created.node=fresh;
    self->count=count+1;
    created.set=self;
    const bool inserted=true;
    putEntry(result,fresh,created,inserted);
}
}
