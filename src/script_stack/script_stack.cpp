#include "../script_state/script_state.hpp"
namespace clean_script_stack {
using namespace clean_script_state;
// Shared key prefix and the two words immediately before the text bytes.
struct KeyHeader { String prefix; U hash,length; };
typedef char CheckKeyHeader[sizeof(KeyHeader)==16?1:-1];
extern "C" {
Value* scriptValueAt(State*,int);
void pushScriptNil(State*);
void scriptTypeError(State*,int,int);
float scriptCheckNumber(State*,int);
int sameScriptValue(const Value*,const Value*);
int lessScriptValue(State*,Value*,Value*);
int convertScriptText(State*,Value*);
void stepScriptCollector(State*);
void applyScriptField(State*,Value*,Value*,Value*);
U stringBytes(const char*);
Value* scriptSlot(State* state,int index);

// A missing argument is distinct from a nil slot, whose type is zero.
int scriptTypeAt(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    return slot?slot->type:-1;
}

// Tag 6 supplies a closure. Its byte at +6 identifies a native callback.
int scriptIsNative(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    return !slot?0:slot->type==6 && reinterpret_cast<Byte*>(slot->data.bits)[6];
}

int scriptIsString(State* state,int index)
{
    int type=scriptTypeAt(state,index);
    return type==4 || type==3;
}

int scriptEqualRaw(State* state,int first,int second)
{
    Value* a=scriptValueAt(state,first);
    Value* b=scriptValueAt(state,second);
    return (!a || !b)?0:sameScriptValue(a,b);
}

int scriptLess(State* state,int first,int second)
{
    Value* a=scriptValueAt(state,first);
    Value* b=scriptValueAt(state,second);
    return (!a || !b)?0:lessScriptValue(state,a,b);
}

int scriptToBoolean(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    return slot && slot->type && (slot->type!=1 || slot->data.bits);
}

// A converted value is interned in place. The VM owns the header and its trailing text.
const char* scriptToText(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    if(!slot)return 0;
    else if(slot->type==4)return reinterpret_cast<const char*>(slot->data.bits)+16;
    else{
        const char* text=0;
        if(convertScriptText(state,slot))text=reinterpret_cast<const char*>(slot->data.bits)+16;
        if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
        return text;
    }
}

U scriptTextLength(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    if(!slot)return 0;
    else if(slot->type==4)return reinterpret_cast<const KeyHeader*>(slot->data.bits)->length;
    else{
        U length=0;
        if(convertScriptText(state,slot))length=reinterpret_cast<const KeyHeader*>(slot->data.bits)->length;
        return length;
    }
}

// A full user value includes a 16-byte header. Light user values hold the pointer directly.
void* scriptUserData(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    if(!slot)return 0;
    switch(slot->type){
    case 7:return reinterpret_cast<Byte*>(slot->data.bits)+16;
    case 2:return reinterpret_cast<void*>(slot->data.bits);
    default:return 0;
    }
}

State* scriptToState(State* state,int index)
{
    Value* slot=scriptValueAt(state,index);
    return !slot || slot->type!=8?0:reinterpret_cast<State*>(slot->data.bits);
}

// The VM checks collection before taking a slot from the current stack.
void pushScriptKey(State* state,const char* text,U length)
{
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
    Value* slot=state->top;
    slot->type=4;
    slot->data.bits=reinterpret_cast<U>(internScriptKey(state,text,length));
    ++state->top;
}

void pushScriptName(State* state,const char* text)
{
    if(!text)pushScriptNil(state);
    else pushScriptKey(state,text,stringBytes(text));
}

void pushScriptTable(State* state)
{
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
    Value* slot=state->top;
    slot->type=5;
    slot->data.table=newScriptTable(state,0,0);
    ++state->top;
}

// A valid table index and two populated slots are required before the call.
void assignScriptPair(State* state,int index)
{
    Value* table=scriptSlot(state,index);
    applyScriptField(state,table,state->top-2,state->top-1);
    state->top-=2;
}

void scriptCheckType(State* state,int index,int wanted)
{
    if(scriptTypeAt(state,index)!=wanted)scriptTypeError(state,index,wanted);
}

const char* scriptCheckText(State* state,int index,U* length)
{
    const char* text=scriptToText(state,index);
    if(!text)scriptTypeError(state,index,4);
    if(length)*length=scriptTextLength(state,index);
    return text;
}

// Only missing or nil arguments select the fallback. The output length is optional.
const char* scriptOptionalText(State* state,int index,const char* fallback,U* length)
{
    if(scriptTypeAt(state,index)<=0){
        if(length)*length=fallback?stringBytes(fallback):0;
        return fallback;
    }
    return scriptCheckText(state,index,length);
}

float scriptOptionalNumber(State* state,int index,float fallback)
{
    if(scriptTypeAt(state,index)<=0)return fallback;
    return scriptCheckNumber(state,index);
}
}
}
