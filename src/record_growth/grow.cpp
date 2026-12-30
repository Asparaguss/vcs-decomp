#include "../vectors/store.hpp"
#include "../vectors/placement.hpp"
namespace clean_record_growth {
using clean_vectors::Kind;
using clean_heap::U;
using clean_heap::Byte;
using clean_heap::allocateBytes;
using clean_heap::releaseBytes;
using clean_buckets::retryAllocation;

static inline const U& greaterCount(const U& a,const U& b)
{
    return a<b?b:a;
}
static inline void* getBytes(U bytes)
{
    void* p=allocateBytes(bytes);
    if(!p)p=retryAllocation(bytes);
    return p;
}
static inline void* storage(U count,U stride)
{
    void* p=0;
    if(count)p=getBytes(count*stride);
    return p;
}
static inline void release(void* p)
{
    if(p)releaseBytes(static_cast<Byte*>(p));
}

// These independent vectors own their buffers. Element payloads are opaque,
// word-aligned, non-owning records. The callers pass a one-byte category tag.
// Preconditions: live half-open ranges, no count or byte overflow, successful
// nonzero storage (including the retry), and position == end if atEnd is set.
// The inserted reference may alias a live record. Copy before retiring storage.
// The four category temporaries preserve dispatch for trivial record lifetimes.
namespace wordpair {
struct WordPair { U words[2]; };
typedef WordPair Entry;

struct Store {
    Entry *first,*end,*limit;
    U size()const{return end-first;}
};
static inline void construct(Entry* dest,const Entry& value)
{
    new(static_cast<void*>(dest)) Entry(value);
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest,const Kind&)
{
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Entry* fill(Entry* dest,U n,const Entry& value,const Kind&)
{
    for(;n;--n,++dest)construct(dest,value);
    return dest;
}
static inline void destroy(Entry* first,Entry* last,const Kind&)
{
    while(first!=last){
        first->~Entry();
        ++first;
    }
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(first,last,dest,tag);
}
static inline Entry* fill(Entry* dest,U n,const Entry& value)
{
    const Kind& tag=Kind();
    return fill(dest,n,value,tag);
}
static inline void destroy(Entry* first,Entry* last)
{
    const Kind& tag=Kind();
    destroy(first,last,tag);
}
static inline Entry* copySuffix(Store* self,Entry* position,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(position,self->end,dest,tag);
}
extern "C" void growWordPairRecords(Store* self,Entry* position,const Entry& value,const Kind&,U n,Byte atEnd)
{
    U old=self->size();
    U count=old+greaterCount(old,n);
    Entry* fresh=static_cast<Entry*>(storage(count,sizeof(Entry)));
    Entry* dest=transfer(self->first,position,fresh);
    if(n==1){
        construct(dest,value);
        ++dest;
    }else{
        dest=fill(dest,n,value);
    }
    if(!atEnd)dest=copySuffix(self,position,dest);
    destroy(self->first,self->end);
    release(self->first);
    Entry* limit=fresh+count;
    self->first=fresh;
    self->end=dest;
    self->limit=limit;
}
}

namespace wordfields {
// This caller copies fields in order even when appending without growth.
struct WordFields {
    U first,second;
    WordFields(const WordFields& x):first(x.first),second(x.second){}
};
typedef WordFields Entry;

struct Store {
    Entry *first,*end,*limit;
    U size()const{return end-first;}
};
static inline void construct(Entry* dest,const Entry& value)
{
    new(static_cast<void*>(dest)) Entry(value);
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest,const Kind&)
{
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Entry* fill(Entry* dest,U n,const Entry& value,const Kind&)
{
    for(;n;--n,++dest)construct(dest,value);
    return dest;
}
static inline void destroy(Entry* first,Entry* last,const Kind&)
{
    while(first!=last){
        first->~Entry();
        ++first;
    }
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(first,last,dest,tag);
}
static inline Entry* fill(Entry* dest,U n,const Entry& value)
{
    const Kind& tag=Kind();
    return fill(dest,n,value,tag);
}
static inline void destroy(Entry* first,Entry* last)
{
    const Kind& tag=Kind();
    destroy(first,last,tag);
}
static inline Entry* copySuffix(Store* self,Entry* position,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(position,self->end,dest,tag);
}
extern "C" void growWordFieldsRecords(Store* self,Entry* position,const Entry& value,const Kind&,U n,Byte atEnd)
{
    U old=self->size();
    U count=old+greaterCount(old,n);
    Entry* fresh=static_cast<Entry*>(storage(count,sizeof(Entry)));
    Entry* dest=transfer(self->first,position,fresh);
    if(n==1){
        construct(dest,value);
        ++dest;
    }else{
        dest=fill(dest,n,value);
    }
    if(!atEnd)dest=copySuffix(self,position,dest);
    destroy(self->first,self->end);
    release(self->first);
    Entry* limit=fresh+count;
    self->first=fresh;
    self->end=dest;
    self->limit=limit;
}
}

namespace wordtriple {
struct WordTriple { U words[2]; Byte flags[4]; };
typedef WordTriple Entry;

struct Store {
    Entry *first,*end,*limit;
    U size()const{return end-first;}
};
static inline void construct(Entry* dest,const Entry& value)
{
    new(static_cast<void*>(dest)) Entry(value);
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest,const Kind&)
{
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Entry* fill(Entry* dest,U n,const Entry& value,const Kind&)
{
    for(;n;--n,++dest)construct(dest,value);
    return dest;
}
static inline void destroy(Entry* first,Entry* last,const Kind&)
{
    while(first!=last){
        first->~Entry();
        ++first;
    }
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(first,last,dest,tag);
}
static inline Entry* fill(Entry* dest,U n,const Entry& value)
{
    const Kind& tag=Kind();
    return fill(dest,n,value,tag);
}
static inline void destroy(Entry* first,Entry* last)
{
    const Kind& tag=Kind();
    destroy(first,last,tag);
}
static inline Entry* copySuffix(Store* self,Entry* position,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(position,self->end,dest,tag);
}
extern "C" void growWordTripleRecords(Store* self,Entry* position,const Entry& value,const Kind&,U n,Byte atEnd)
{
    U old=self->size();
    U count=old+greaterCount(old,n);
    Entry* fresh=static_cast<Entry*>(storage(count,sizeof(Entry)));
    Entry* dest=transfer(self->first,position,fresh);
    if(n==1){
        construct(dest,value);
        ++dest;
    }else{
        dest=fill(dest,n,value);
    }
    if(!atEnd)dest=copySuffix(self,position,dest);
    destroy(self->first,self->end);
    release(self->first);
    Entry* limit=fresh+count;
    self->first=fresh;
    self->end=dest;
    self->limit=limit;
}
}

namespace sixword {
struct SixWord { U words[6]; };
typedef SixWord Entry;

struct Store {
    Entry *first,*end,*limit;
    U size()const{return end-first;}
};
static inline void construct(Entry* dest,const Entry& value)
{
    new(static_cast<void*>(dest)) Entry(value);
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest,const Kind&)
{
    for(;first!=last;++first,++dest)construct(dest,*first);
    return dest;
}
static inline Entry* fill(Entry* dest,U n,const Entry& value,const Kind&)
{
    for(;n;--n,++dest)construct(dest,value);
    return dest;
}
static inline void destroy(Entry* first,Entry* last,const Kind&)
{
    while(first!=last){
        first->~Entry();
        ++first;
    }
}
static inline Entry* transfer(Entry* first,Entry* last,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(first,last,dest,tag);
}
static inline Entry* fill(Entry* dest,U n,const Entry& value)
{
    const Kind& tag=Kind();
    return fill(dest,n,value,tag);
}
static inline void destroy(Entry* first,Entry* last)
{
    const Kind& tag=Kind();
    destroy(first,last,tag);
}
static inline Entry* copySuffix(Store* self,Entry* position,Entry* dest)
{
    const Kind& tag=Kind();
    return transfer(position,self->end,dest,tag);
}
extern "C" void growSixWordRecords(Store* self,Entry* position,const Entry& value,const Kind&,U n,Byte atEnd)
{
    U old=self->size();
    U count=old+greaterCount(old,n);
    Entry* fresh=static_cast<Entry*>(storage(count,sizeof(Entry)));
    Entry* dest=transfer(self->first,position,fresh);
    if(n==1){
        construct(dest,value);
        ++dest;
    }else{
        dest=fill(dest,n,value);
    }
    if(!atEnd)dest=copySuffix(self,position,dest);
    destroy(self->first,self->end);
    release(self->first);
    Entry* limit=fresh+count;
    self->first=fresh;
    self->end=dest;
    self->limit=limit;
}
}
}
