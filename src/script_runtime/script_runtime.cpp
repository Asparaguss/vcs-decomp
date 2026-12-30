#include "../script_state/script_state.hpp"
namespace clean_script_runtime {
using namespace clean_script_state;
extern "C" {
void resizeScriptFrames(State*,int);
void scriptError(void*,const char*,...);
Value* scriptStartCall(State*,Value*);
Value* interpretScript(State*);
void notifyScriptHook(State*,int,int);
int scriptFormatError(State*,const char*,...);
int scriptArgumentError(State*,int,const char*);
int scriptTypeAt(State*,int);
float scriptToNumber(State*,int);
int scriptIsNumber(State*,int);
void scriptSetTop(State*,int);
U markScriptObjects(State*);
extern const char scriptNativeOverflow[17];
extern const char scriptSpaceError[20];
extern const char scriptNeedValue[15];
State* createScriptThread(State* owner);
int reserveScriptStack(State* state,int count);

void restoreScriptLimits(State* state)
{
    state->last=state->stack+state->slotCount-1;
    if(state->frameCount>4096 && state->current-state->frames+1<4096)
        resizeScriptFrames(state,4096);
}

void trimScriptMemory(State* state,U pending)
{
    // Name counts use the signed range. Buffer sizes and thresholds are unsigned.
    if(int(state->memory->usedNames)<int(state->memory->nameCapacity)/4 && int(state->memory->nameCapacity)>64)
        resizeScriptNames(state,int(state->memory->nameCapacity)/2);
    if(state->memory->bufferBytes>64){
        U size=state->memory->bufferBytes/2;
        state->memory->buffer=reallocateVector(state,state->memory->buffer,state->memory->bufferBytes,size);
        state->memory->bufferBytes=size;
    }
    state->memory->threshold=2*state->memory->used-pending;
}

void stepScriptCollector(State* state)
{
    U pending=markScriptObjects(state);
    collectScriptObjects(state,0);
    trimScriptMemory(state,pending);
    runScriptFinalizers(state);
}

State* pushScriptThread(State* state)
{
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
    State* child=createScriptThread(state);
    Value* slot=state->top;
    slot->type=8;
    slot->data.bits=reinterpret_cast<U>(child);
    ++state->top;
    return child;
}

Value* runScriptReturnHooks(State* state,Value* first)
{
    // Hook dispatch may move the value array. Preserve a PSP byte offset.
    U offset=reinterpret_cast<U>(first)-reinterpret_cast<U>(state->stack);
    notifyScriptHook(state,1,-1);
    if(!(state->current->state&1))
        // Frame::fields[2] is the tail-call count, decremented even on zero.
        while((*reinterpret_cast<U*>(reinterpret_cast<Byte*>(state->current)+20))--)notifyScriptHook(state,4,-1);
    return reinterpret_cast<Value*>(reinterpret_cast<U>(state->stack)+offset);
}

void finishScriptCall(State* state,int count,Value* first)
{
    if(state->status&2)first=runScriptReturnHooks(state,first);
    Value* dest=state->base-1;
    --state->current;
    state->base=state->current->base;
    // A negative result count forwards all available values.
    while(count && first<state->top){
        Value* from=first++;
        Value* to=dest++;
        to->type=from->type;
        to->data=from->data;
        --count;
    }
    while(count-- > 0)(dest++)->type=0;
    state->top=dest;
}

void executeScriptCall(State* state,Value* function,int count)
{
    if(++state->depth>=200){
        if(state->depth==200)scriptError(state,scriptNativeOverflow);
        else if(state->depth>224)throwScriptStatus(state,5);
    }
    Value* first=scriptStartCall(state,function);
    if(!first)first=interpretScript(state);
    finishScriptCall(state,count,first);
    --state->depth;
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
}

void callScript(State* state,int args,int results)
{
    executeScriptCall(state,state->top-args-1,results);
}

void requireScriptSpace(State* state,int extra,const char* message)
{
    if(!reserveScriptStack(state,extra))scriptFormatError(state,scriptSpaceError,message);
}

void requireScriptValue(State* state,int index)
{
    if(scriptTypeAt(state,index)==-1)scriptArgumentError(state,index,scriptNeedValue);
}

int popScriptInteger(State* state,int count)
{
    int result=int(scriptToNumber(state,-1));
    if(!result && !scriptIsNumber(state,-1))result=-1;
    scriptSetTop(state,-count-1);
    return result;
}
}
}
