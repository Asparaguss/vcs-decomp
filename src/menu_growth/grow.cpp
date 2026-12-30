#include "../menu_actions/widget.hpp"
namespace clean_menu_actions {
extern "C" Text* allocateMenuText(Text*,const Text*);
}
namespace clean_menu_growth {
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;
using clean_vectors::Kind;

// Both vectors own one independently allocated byte string per entry.
// Preserve the opaque scalar words without copying the three padding bytes.
static inline void release(clean_menu_actions::Text* owner,char* data){
    if(owner && owner->first)releaseBytes(reinterpret_cast<Byte*>(owner->first));
}
struct Name:clean_menu_actions::Text {
    ~Name(){release(this,first);}
    Name(const Name& src){allocateMenuText(this,&src);}
};
struct Row { Byte code; U a,b,c,d,e; Name name; };
static inline void* getBytes(U bytes){
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline const U& maxCount(const U& a,const U& b){return a<b?b:a;}

struct NameStore {
    Name *first,*end,*limit;
    static Name* reserve(U count){
        return count?static_cast<Name*>(getBytes(sizeof(Name)*count)):0;
    }
    static U itemCount(const NameStore* in){return in->end-in->first;}
    static void construct(Name* dest,const Name& value){new (dest) Name(value);}
    static Name* cloneRange(Name* first,Name* last,Name* dest,const Kind&){
        for(;first!=last;++first,++dest)construct(dest,*first);
        return dest;
    }
    static Name* fill(Name* dest,U n,const Name& value,const Kind&){
        for(;n;--n,++dest)construct(dest,value);
        return dest;
    }
    static void discard(Name* first,Name* last,const Kind&){
        for(;first!=last;++first)first->~Name();
    }
    static void destroyRange(Name* first,Name* last){
        const Kind& tag=Kind();
        discard(first,last,tag);
    }
};

struct RowStore {
    Row *first,*end,*limit;
    static Row* reserve(U count){
        return count?static_cast<Row*>(getBytes(sizeof(Row)*count)):0;
    }
    static U itemCount(const RowStore* in){return in->end-in->first;}
    static void construct(Row* dest,const Row& value){new (dest) Row(value);}
    static Row* cloneRange(Row* first,Row* last,Row* dest,const Kind&){
        for(;first!=last;++first,++dest)construct(dest,*first);
        return dest;
    }
    static Row* fill(Row* dest,U n,const Row& value,const Kind&){
        for(;n;--n,++dest)construct(dest,value);
        return dest;
    }
    static void discard(Row* first,Row* last,const Kind&){
        for(;first!=last;++first)first->~Row();
    }
    static void destroyRange(Row* first,Row* last){
        const Kind& tag=Kind();
        discard(first,last,tag);
    }
};

typedef char validSizes[sizeof(Name)==12 && sizeof(Row)==36 &&
                        sizeof(NameStore)==12 && sizeof(RowStore)==12 ? 1 : -1];

// Position is in the old range, and atEnd implies position == end.
// All counts fit. Nonempty allocations succeed or do not return.
// Complete each copy before releasing old strings in case entry aliases one.
extern "C" void growMenuNames(NameStore* list,Name* pos,const Name& entry,const Kind&,U n,bool atEnd)
{
    U old=NameStore::itemCount(list);
    U count=old+maxCount(U(old),n);
    Name* fresh=NameStore::reserve(count);
    Name* p=NameStore::cloneRange(list->first,pos,fresh,Kind());
    if(n==1){
        NameStore::construct(p,entry);
        ++p;
    }else p=NameStore::fill(p,n,entry,Kind());
    if(!atEnd)p=NameStore::cloneRange(pos,list->end,p,Kind());
    NameStore::destroyRange(list->first,list->end);
    if(list->first)releaseBytes(reinterpret_cast<Byte*>(list->first));
    Name* limit=fresh+count;
    list->first=fresh;
    list->end=p;
    list->limit=limit;
}
extern "C" void growMenuRows(RowStore* list,Row* pos,const Row& entry,const Kind&,U n,bool atEnd)
{
    U old=RowStore::itemCount(list);
    U count=old+maxCount(U(old),n);
    Row* fresh=RowStore::reserve(count);
    Row* p=RowStore::cloneRange(list->first,pos,fresh,Kind());
    if(n==1){
        RowStore::construct(p,entry);
        ++p;
    }else p=RowStore::fill(p,n,entry,Kind());
    if(!atEnd)p=RowStore::cloneRange(pos,list->end,p,Kind());
    RowStore::destroyRange(list->first,list->end);
    if(list->first)releaseBytes(reinterpret_cast<Byte*>(list->first));
    Row* limit=fresh+count;
    list->first=fresh;
    list->end=p;
    list->limit=limit;
}
}
