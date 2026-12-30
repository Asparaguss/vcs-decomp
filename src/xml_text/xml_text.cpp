#include "../memory/allocator.hpp"
namespace clean_heap {
extern "C" void* reserveArray(U);
extern "C" void freeArray(Byte*);
extern "C" void* copyImage(void*,const void*,U);
}
namespace clean_text {
extern "C" clean_heap::U stringBytes(const char*);
}
namespace clean_xml {
using namespace clean_heap;
using clean_text::stringBytes;
// Owns one byte array. A zero capacity represents absent storage.
struct String {
    char* data;
    U capacity,used;
    U length() const { return capacity ? used : 0; }
};
typedef char StringSize[sizeof(String)==12?1:-1];

static inline void dispose(char* p)
{
    if(p)freeArray(reinterpret_cast<Byte*>(p));
}
static inline char* storage(U bytes)
{
    return static_cast<char*>(reserveArray(bytes));
}
static inline void copyText(char* out,const char* in)
{
    copyImage(out,in,stringBytes(in)+1);
}
extern "C" {
String* initXmlString(String* self,const char* text)
{
    if(!text){
        self->capacity=0;
        self->data=0;
        self->used=0;
        return self;
    }
    U bytes=stringBytes(text)+1;
    char* fresh=storage(bytes);
    copyImage(fresh,text,bytes);
    self->capacity=bytes;
    self->data=fresh;
    self->used=bytes-1;
    return self;
}

void appendXmlSpan(String* self,const char* text,U limit)
{
    U n=0;
    const char* p=text;
    // The byte at the limit is read before testing the count.
    while(*p && n<limit){++p;++n;}
    if(!n)return;
    U bytes=n+self->length()+1;
    if(self->capacity<bytes){
        U capacity=bytes*2;
        char* fresh=storage(capacity);
        *fresh=0;
        if(self->capacity && self->data)copyImage(fresh,self->data,self->length());
        copyImage(fresh+self->length(),text,n);
        if(self->capacity)dispose(self->data);
        self->data=fresh;
        self->capacity=capacity;
    }else copyImage(self->data+self->length(),text,n);
    self->used=bytes-1;
    self->data[self->used]=0;
}

void appendXmlText(String* self,const char* text)
{
    U bytes=stringBytes(text)+self->length()+1;
    if(self->capacity<bytes){
        U capacity=bytes*2;
        char* fresh=storage(capacity);
        *fresh=0;
        if(self->capacity && self->data)copyImage(fresh,self->data,self->length()+1);
        copyText(fresh+self->length(),text);
        if(self->capacity)dispose(self->data);
        self->data=fresh;
        self->capacity=capacity;
    }else copyText(self->data+self->length(),text);
    self->used=bytes-1;
}
}
}
