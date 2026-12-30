// Stack access, table access and protected calls of the script interface.
#include "api.hpp"
namespace clean_script_api {
// Reports whether current use stays below the new limit.
static inline bool setMemoryLimit(State* state,U bytes)
{
    state->memory->threshold=bytes;
    U limit=state->memory->threshold;
    return state->memory->used<limit;
}
extern "C" {
Value* scriptSlot(State* state,int index)
{
    if(index>0)return state->base+index-1;
    else{
        Value* slot=specialScriptValue(state,index);
        return slot;
    }
}
void pushScriptValue(State* state,const Value* value)
{
    {
        const Value* from=value;
        Value* to=state->top;
        to->type=from->type;
        to->data=from->data;
    }
    raiseTop(state);
}
int reserveScriptStack(State* state,int count)
{
    int result;
    if(state->top-state->base+count>2048)result=0;
    else{
        ensureStack(state,count);
        if(state->current->limit<state->top+count)state->current->limit=state->top+count;
        result=1;
    }
    return result;
}
void replaceScriptValue(State* state,int index)
{
    {
        const Value* from=state->top-1;
        Value* to=scriptSlot(state,index);
        to->type=from->type;
        to->data=from->data;
    }
    state->top--;
}
void copyScriptValue(State* state,int index)
{
    {
        const Value* from=scriptSlot(state,index);
        Value* to=state->top;
        to->type=from->type;
        to->data=from->data;
    }
    ++state->top;
}
const char* scriptTypeName(State*,int type)
{
    return type==-1?noScriptType:scriptTypeNames[type];
}
const char* pushScriptFormatList(State* state,const char* format,ArgumentList values)
{
    collectIfDue(state);
    return formatScriptText(state,format,values);
}
void readScriptPair(State* state,int index)
{
    {
        const Value* table=scriptSlot(state,index);
        const Value* from=readScriptValue(state,table,state->top-1,0);
        Value* to=state->top-1;
        to->type=from->type;
        to->data=from->data;
    }
}
void readScriptRaw(State* state,int index)
{
    {
        Value* table=scriptSlot(state,index);
        const Value* from=findEntry(table->data.table,state->top-1);
        Value* to=state->top-1;
        to->type=from->type;
        to->data=from->data;
    }
}
void readScriptIndex(State* state,int index,int number)
{
    {
        Value* table=scriptSlot(state,index);
        const Value* from=findScriptIndex(table->data.table,number);
        Value* to=state->top;
        to->type=from->type;
        to->data=from->data;
    }
    ++state->top;
}
void pushScriptEnvironment(State* state,int index)
{
    {
        Value* slot=scriptSlot(state,index);
        const Value* from=slot->type==6 && !reinterpret_cast<Closure*>(slot->data.bits)->native?
            &reinterpret_cast<Closure*>(slot->data.bits)->body.script.environment:&state->globals;
        Value* to=state->top;
        to->type=from->type;
        to->data=from->data;
    }
    ++state->top;
}
void assignScriptRaw(State* state,int index)
{
    {
        Value* table=scriptSlot(state,index);
        const Value* from=state->top-1;
        Value* to=addEntry(state,table->data.table,state->top-2);
        to->type=from->type;
        to->data=from->data;
    }
    state->top-=2;
}
void assignScriptIndex(State* state,int index,int number)
{
    {
        Value* table=scriptSlot(state,index);
        const Value* from=state->top-1;
        Value* to=insertScriptIndex(state,table->data.table,number);
        to->type=from->type;
        to->data=from->data;
    }
    --state->top;
}
void runScriptCall(State* state,void* data)
{
    CallRequest* request=static_cast<CallRequest*>(data);
    executeScriptCall(state,request->function,request->results);
}
int callScriptProtected(State* state,int arguments,int results,int handler)
{
    CallRequest request;
    int offset=handler==0?0:reinterpret_cast<char*>(scriptSlot(state,handler))-reinterpret_cast<char*>(state->stack);
    request.function=state->top-(arguments+1);
    request.results=results;
    return guardScriptCall(state,runScriptCall,&request,reinterpret_cast<char*>(request.function)-reinterpret_cast<char*>(state->stack),offset);
}
int loadScript(State* state,ChunkReader read,void* data,const char* label)
{
    Stream stream;
    if(!label)label=unnamedChunk;
    openScriptStream(&stream,read,data,label);
    int first=peekScriptStream(&stream);
    return parseScriptGuarded(state,&stream,first==binaryMark[0]);
}
int dumpScript(State* state,ChunkWriter write,void* data)
{
    int result;
    Value* value=state->top-1;
    if(value->type==6 && !reinterpret_cast<Closure*>(value->data.bits)->native && !reinterpret_cast<Closure*>(value->data.bits)->count){
        writeScriptProto(state,reinterpret_cast<Closure*>(value->data.bits)->body.script.proto,write,data);
        result=1;
    }else result=0;
    return result;
}
void setScriptThreshold(State* state,int kilobytes)
{
    bool within;
    if(U(kilobytes)>~0u>>10)within=setMemoryLimit(state,~0u);
    else within=setMemoryLimit(state,U(kilobytes)<<10);
    if(!within)stepScriptCollector(state);
}
void joinScriptValues(State* state,int count)
{
    collectIfDue(state);
    if(count>=2){
        concatScriptValues(state,count,state->top-state->base-1);
        state->top-=count-1;
    }else if(count==0){
        Value* to=state->top;
        to->type=4;
        to->data.bits=reinterpret_cast<U>(internScriptKey(state,0,0));
        ++state->top;
    }
}
const char* scriptCapture(State* state,int index,int number,Value** slot)
{
    Value* function=scriptSlot(state,index);
    if(function->type!=6)return 0;
    Closure* closure=reinterpret_cast<Closure*>(function->data.bits);
    if(closure->native){
        if(number>closure->count)return 0;
        *slot=&closure->body.callback.captures[number-1];
        return emptyScriptText;
    }else{
        Prototype* proto=closure->body.script.proto;
        if(number>proto->nameCapacity)return 0;
        *slot=closure->body.script.captures[number-1]->slot;
        return reinterpret_cast<const char*>(proto->names[number-1])+16;
    }
}
}
}
