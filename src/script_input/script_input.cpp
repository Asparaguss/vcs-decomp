#include "../script_state/script_state.hpp"
namespace clean_heap {
extern "C" void* copyImage(void*,const void*,unsigned);
}
namespace clean_script_emitter {
extern "C" void scriptError(void*,const char*,...);
}
namespace clean_script_input {
using namespace clean_script_state;
using clean_heap::copyImage;
using clean_script_emitter::scriptError;
struct Stream {
    U remaining;
    const char* next;
    const char* (*read)(State*,void*,U*);
    void* opaque;
    const char* label;
};
struct Buffer { char* data; U bytes; };
struct Reader {
    State* state;
    Stream* stream;
    Buffer* buffer;
    int swap;
    const char* source;
};
typedef char Sizes[sizeof(Stream)==20 && sizeof(Reader)==20 && sizeof(Buffer)==8 ? 1:-1];
extern "C" {
extern const char truncatedChunk[],negativeCount[];
char* reserveScriptBuffer(State*,Buffer*,U);

int fillScriptStream(Stream* stream)
{
    U n;
    const char* data=stream->read(0,stream->opaque,&n);
    if(!data || !n)return -1;
    stream->remaining=n-1;
    stream->next=data;
    return *stream->next++ & 255;
}

int peekScriptStream(Stream* stream)
{
    if(!stream->remaining){
        int c=fillScriptStream(stream);
        if(c==-1)return c;
        ++stream->remaining;
        --stream->next;
    }
    return *stream->next & 255;
}

U readScriptStream(Stream* stream,void* out,U bytes)
{
    while(bytes){
        if(!stream->remaining){
            if(fillScriptStream(stream)==-1)return bytes;
            ++stream->remaining;
            --stream->next;
        }
        U chunk=stream->remaining<bytes ? stream->remaining : bytes;
        copyImage(out,stream->next,chunk);
        stream->remaining-=chunk;
        stream->next+=chunk;
        out=static_cast<char*>(out)+chunk;
        bytes-=chunk;
    }
    return 0;
}

void reportTruncated(Reader* r)
{
    scriptError(r->state,truncatedChunk,r->source);
}
int loadScriptByte(Reader* r)
{
    int c=r->stream->remaining-- ? (*r->stream->next++ & 255) : fillScriptStream(r->stream);
    if(c==-1)reportTruncated(r);
    return c;
}
void loadScriptBlock(Reader* r,void* dest,U n)
{
    if(readScriptStream(r->stream,dest,n))reportTruncated(r);
}
void loadScriptScalar(Reader* r,void* dest,U n)
{
    if(r->swap){
        // Unsigned PSP addresses let the cursor retire past the first byte
        // without ever forming an out-of-range pointer.
        U cursor=reinterpret_cast<U>(dest)+n-1;
        U remaining=n;
        while(remaining--)*reinterpret_cast<Byte*>(cursor--)=loadScriptByte(r);
    }else loadScriptBlock(r,dest,n);
}
void loadScriptArray(Reader* r,void* dest,int count,U bytes)
{
    if(r->swap){
        Byte* out=static_cast<Byte*>(dest);
        while(count--){
            U cursor=reinterpret_cast<U>(out+bytes)-1;
            U n=bytes;
            while(n--)*reinterpret_cast<Byte*>(cursor--)=loadScriptByte(r);
            out+=bytes;
        }
    }else loadScriptBlock(r,dest,count*bytes);
}
int loadScriptCount(Reader* r)
{
    int n;
    loadScriptScalar(r,&n,sizeof(n));
    if(n<0)scriptError(r->state,negativeCount,r->source);
    return n;
}
U loadScriptSize(Reader* r)
{
    U n;
    loadScriptScalar(r,&n,sizeof(n));
    return n;
}
float loadScriptNumber(Reader* r)
{
    float n;
    loadScriptScalar(r,&n,sizeof(n));
    return n;
}
String* loadScriptString(Reader* r)
{
    U bytes=loadScriptSize(r);
    if(!bytes)return 0;
    else{
        char* data=reserveScriptBuffer(r->state,r->buffer,bytes);
        loadScriptBlock(r,data,bytes);
        return internScriptKey(r->state,data,bytes-1);
    }
}
}
}
