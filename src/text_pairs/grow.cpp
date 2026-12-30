#include "../text/types.hpp"
#include "../vectors/store.hpp"
#include "../vectors/placement.hpp"
namespace clean_text_growth {
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::Heap;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::Kind;

extern "C" {
extern char emptyText;
extern Heap object_08bc6500;
void initText(clean_text::Text*,const char*,U);
void releaseImage(Heap*,Byte*);
}

struct Text:clean_text::Text {
    Text(const Text& src){initText(this,src.data,src.count);}
};
struct Entry { Text text; Byte first,second; };
struct Store { Entry *first,*end,*limit; };
typedef char validSizes[sizeof(Entry)==12 && sizeof(Store)==12 ? 1 : -1];

static inline void* getBytes(U bytes){
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline Entry* reserve(U count){
    return count?static_cast<Entry*>(getBytes(sizeof(Entry)*count)):0;
}
static inline U itemCount(const Store* in){return in->end-in->first;}
static inline const U& maxCount(const U& a,const U& b){return a<b?b:a;}
static inline void construct(Entry* dest,const Entry& value){new (dest) Entry(value);}
static inline Entry* cloneRange(Entry* first,Entry* last,Entry* dest,const Kind&){
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Entry* fill(Entry* dest,U n,const Entry& value,const Kind&){
    for(;n;--n,++dest)construct(dest,value);
    return dest;
}
static inline void drop(Text* text){
    if(text && text->data!=&emptyText)releaseImage(&object_08bc6500,reinterpret_cast<Byte*>(text->data));
}
static inline void discard(Entry* first,Entry* last,const Kind&){
    for(;first!=last;++first)if(first)drop(&first->text);
}
static inline void destroyRange(Entry* first,Entry* last){
    const Kind& tag=Kind();
    discard(first,last,tag);
}

// The old vector owns its text storage except for the shared empty string.
// The incoming reference can alias a live entry. Copy all live fields first.
// atEnd requires pos == end. The caller supplies bounded counts and valid
// ranges. Nonzero allocation succeeds, including any retry, or does not return.
extern "C" void growTextPairs(Store* list,Entry* pos,const Entry& entry,const Kind&,U n,bool atEnd)
{
    U old=itemCount(list);
    U count=old+maxCount(U(old),n);
    Entry* fresh=reserve(count);
    Entry* p=cloneRange(list->first,pos,fresh,Kind());
    if(n==1){
        construct(p,entry);
        ++p;
    }else p=fill(p,n,entry,Kind());
    if(!atEnd)p=cloneRange(pos,list->end,p,Kind());
    destroyRange(list->first,list->end);
    if(list->first)releaseBytes(reinterpret_cast<Byte*>(list->first));
    Entry* limit=fresh+count;
    list->first=fresh;
    list->end=p;
    list->limit=limit;
}
}
