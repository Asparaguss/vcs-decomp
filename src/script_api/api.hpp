#ifndef SCRIPT_API_HPP
#define SCRIPT_API_HPP
#include "../script_state/script_state.hpp"
#include "../emitter/emitter.hpp"
// The embedded interpreter follows the public design of Lua 5.0
// (Copyright (C) 1994-2004 Tecgraf, PUC-Rio, MIT license). Names here are descriptive.
namespace clean_script_input {
using namespace clean_script_state;
// The same type as in script_input.cpp, which defines peekScriptStream. Keep both definitions equal.
struct Stream {
    U remaining;
    const char* next;
    const char* (*read)(State*,void*,U*);
    void* opaque;
    const char* label;
};
}
namespace clean_script_api {
using namespace clean_script_state;
using clean_script_input::Stream;
using clean_script_emitter::Constant;
typedef int (*Callback)(State*);
typedef void* ArgumentList;
typedef const char* (*ChunkReader)(State*,void*,U*);
typedef int (*ChunkWriter)(State*,const void*,U,void*);
enum { RegistryIndex=-10000,GlobalsIndex=-10001 };
// Compiled function body. The compiler's own view of it is in emitter/emitter.hpp.
struct Prototype {
    U prefix[2];
    Value* values;
    U* code;
    Prototype** children;
    int* lines;
    void* locals;
    String** names; // Text bytes follow the 16-byte header.
    void* source;
    int nameCapacity,valueCapacity,codeCapacity,lineCapacity,childCapacity,localCapacity,firstLine;
    U gray;
    Byte namesUsed,parameters,variable,maxStack;
};
typedef char PrototypeSize[sizeof(Prototype)==72?1:-1];
struct Capture {U prefix[2];Value* slot;};
struct Closure {
    U next;
    Byte kind,marks,native,count;
    U gray;
    union {
        struct {Callback run;Value captures[1];} callback;
        struct {Prototype* proto;Value environment;Capture* captures[1];} script;
    } body;
};
struct CallRequest {Value* function;int results;};
extern "C" {
extern const char noScriptType[9],unnamedChunk[2],binaryMark[5],emptyScriptText[1];
extern const char* const scriptTypeNames[];
Value* specialScriptValue(State*,int);
Value* scriptSlot(State*,int);
Value* scriptValueAt(State*,int);
void growScriptStack(State*,int);
void stepScriptCollector(State*);
const char* formatScriptText(State*,const char*,ArgumentList);
const Value* readScriptValue(State*,const Value*,Value*,int);
Value* findScriptIndex(Table*,int);
// Declared as in emitter/constants.cpp. Constant is that unit's view of a Value.
Constant* lookupConstant(void* table,Constant* key);
Constant* insertConstant(void* state,void* table,Constant* key);
Value* insertScriptIndex(State*,Table*,int);
void executeScriptCall(State*,Value*,int);
int guardScriptCall(State*,void (*)(State*,void*),void*,int,int);
void openScriptStream(Stream*,ChunkReader,void*,const char*);
int peekScriptStream(Stream*);
int parseScriptGuarded(State*,Stream*,int);
void writeScriptProto(State*,const Prototype*,ChunkWriter,void*);
void concatScriptValues(State*,int,int);
}
typedef char ConstantSize[sizeof(Constant)==sizeof(Value)?1:-1];
static inline Value* findEntry(Table* table,Value* key)
{
    return reinterpret_cast<Value*>(lookupConstant(table,reinterpret_cast<Constant*>(key)));
}
static inline Value* addEntry(State* state,Table* table,Value* key)
{
    return reinterpret_cast<Value*>(insertConstant(state,table,reinterpret_cast<Constant*>(key)));
}
static inline void copyValue(Value* to,const Value* from)
{
    to->type=from->type;
    to->data=from->data;
}
static inline void collectIfDue(State* state)
{
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
}
static inline int stackRoom(State* state)
{
    return reinterpret_cast<const char*>(state->last)-reinterpret_cast<const char*>(state->top);
}
static inline void ensureStack(State* state,int count)
{
    if(stackRoom(state)<=count*int(sizeof(Value)))growScriptStack(state,count);
}
// Claims the slot that was just written and keeps room for one more.
static inline void raiseTop(State* state)
{
    ensureStack(state,1);
    ++state->top;
}
}
#endif
