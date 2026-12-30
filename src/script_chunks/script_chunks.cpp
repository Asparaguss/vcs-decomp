#include "../emitter/emitter.hpp"
#include "../script_state/script_state.hpp"
namespace clean_script_emitter {
extern "C" void scriptError(void*,const char*,...);
}
namespace clean_script_input {
using namespace clean_script_state;
using clean_script_emitter::scriptError;
using clean_script_emitter::Prototype;
using clean_script_emitter::Local;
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
extern "C" {
extern const char mismatchedNames[];
extern const char invalidSignature[],incompatibleSize[],newVersion[],oldVersion[],invalidNumber[];
extern const char luaSignature[5],intLabel[4],sizeLabel[7],instructionLabel[12],opLabel[3],aLabel[2],bLabel[2],cLabel[2],numberLabel[7],binaryLabel[14];
int loadScriptByte(Reader*);
void loadScriptArray(Reader*,void*,int,U);
int loadScriptCount(Reader*);
float loadScriptNumber(Reader*);
String* loadScriptString(Reader*);
Prototype* readScriptProto(Reader*,void*);
U constant_089e6870();

void readProtoCode(Reader* r,Prototype* p)
{
    int n=loadScriptCount(r);
    p->code=static_cast<U*>(reallocateVector(r->state,0,0,n*sizeof(U)));
    p->codeCapacity=n;
    loadScriptArray(r,p->code,n,sizeof(U));
}
void readProtoLocals(Reader* r,Prototype* p)
{
    int i;
    int n=loadScriptCount(r);
    p->locals=static_cast<Local*>(reallocateVector(r->state,0,0,n*sizeof(Local)));
    p->localCapacity=n;
    for(i=0;i<n;++i){
        p->locals[i].name=loadScriptString(r);
        p->locals[i].begin=loadScriptCount(r);
        p->locals[i].end=loadScriptCount(r);
    }
}
void readProtoLines(Reader* r,Prototype* p)
{
    int n=loadScriptCount(r);
    p->lines=static_cast<int*>(reallocateVector(r->state,0,0,n*sizeof(int)));
    p->lineCapacity=n;
    loadScriptArray(r,p->lines,n,sizeof(int));
}
void readProtoNames(Reader* r,Prototype* p)
{
    int n=loadScriptCount(r);
    if(n && n!=p->namesUsed)scriptError(r->state,mismatchedNames,r->source,n,p->namesUsed);
    p->names=static_cast<void**>(reallocateVector(r->state,0,0,n*sizeof(void*)));
    p->nameCapacity=n;
    for(int i=0;i<n;++i)p->names[i]=loadScriptString(r);
}
void checkChunkSignature(Reader* r)
{
    const char* p=luaSignature;
    while(*p && loadScriptByte(r)==*p)++p;
    if(*p)scriptError(r->state,invalidSignature,r->source);
}
void checkChunkWidth(Reader* r,int expected,const char* name)
{
    int actual=loadScriptByte(r)&255;
    if(actual!=expected)scriptError(r->state,incompatibleSize,r->source,name,expected,actual);
}
void readScriptHeader(Reader* r)
{
    checkChunkSignature(r);
    int version=loadScriptByte(r)&255;
    if(version>0x50)scriptError(r->state,newVersion,r->source,version/16,version%16,5,0);
    if(version<0x50)scriptError(r->state,oldVersion,r->source,version/16,version%16,5,0);
    U native=constant_089e6870();
    r->swap=native!=U(loadScriptByte(r)&255);
    checkChunkWidth(r,sizeof(int),intLabel);
    checkChunkWidth(r,sizeof(U),sizeLabel);
    checkChunkWidth(r,sizeof(U),instructionLabel);
    checkChunkWidth(r,6,opLabel);
    checkChunkWidth(r,8,aLabel);
    checkChunkWidth(r,9,bLabel);
    checkChunkWidth(r,9,cLabel);
    checkChunkWidth(r,sizeof(float),numberLabel);
    float number=loadScriptNumber(r);
    const float test=31415926.0f;
    if(int(number)!=int(test))scriptError(r->state,invalidNumber,r->source);
}
Prototype* readChunk(Reader* r)
{
    readScriptHeader(r);
    return readScriptProto(r,0);
}
Prototype* loadBinaryChunk(State* state,Stream* stream,Buffer* buffer)
{
    Reader r;
    const char* s=stream->label;
    if(*s=='@' || *s=='=')r.source=s+1;
    else if(*s==*luaSignature)r.source=binaryLabel;
    else r.source=s;
    r.state=state;
    r.stream=stream;
    r.buffer=buffer;
    return readChunk(&r);
}
}
}
