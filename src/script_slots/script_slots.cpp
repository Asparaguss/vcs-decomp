#include "../script_state/script_state.hpp"
namespace clean_script_slots {
using namespace clean_script_state;
typedef int (*Callback)(State*);
struct UserBlock { U next; Byte kind,marks; Table* link; U size; };
struct NativeClosure { U next; Byte kind,marks,native,count; U link; Callback run; };
struct ScriptClosure { U next; Byte kind,marks,native,count; U link; void* proto; Value environment; };
typedef char Verified[sizeof(UserBlock)==16 && sizeof(NativeClosure)==16 && sizeof(ScriptClosure)==24?1:-1];
static inline void copySlot(Value* dst,const Value* src){
    dst->type=src->type;
    dst->data=src->data;
}
extern "C" {
Value* scriptValueAt(State*,int);
void stepScriptCollector(State*);
NativeClosure* newScriptCallback(State*,int);
int nextScriptKey(State*,Table*,Value*);
UserBlock* newScriptUserBlock(State* state,U size);
const char* scriptCapture(State* state,int index,int number,Value** slot);
Value* scriptSlot(State* state,int index);

// Move the remaining values down before popping the redundant last slot.
void removeScriptValue(State* state,int index)
{
    Value* p=scriptSlot(state,index);
    while(++p<state->top){
        const Value* source=p;
        int type=source->type;
        Value* to=p-1;
        to->type=type;
        to->data=source->data;
    }
    --state->top;
}

// Use the spare top slot to keep the value while opening the requested position.
void insertScriptValue(State* state,int index)
{
    Value* slot=scriptSlot(state,index);
    Value* p=state->top;
    while(p>slot){
        copySlot(p,p-1);
        --p;
    }
    copySlot(slot,state->top);
}

// Native closures reserve one eight-byte slot per captured value after the header.
void pushScriptCallback(State* state,Callback callback,int count)
{
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
    NativeClosure* closure=newScriptCallback(state,count);
    closure->run=callback;
    state->top-=count;
    while(count--){
        Value* dest=reinterpret_cast<Value*>(reinterpret_cast<Byte*>(closure)+16+8*count);
        Value* src=state->top+count;
        dest->type=src->type;
        dest->data=src->data;
    }
    Value* top=state->top;
    top->type=6;
    top->data.bits=reinterpret_cast<U>(closure);
    ++state->top;
}

// The default table is represented as no visible metatable.
int pushScriptMetatable(State* state,int index)
{
    int result;
    Table* link=0;
    Value* slot=scriptValueAt(state,index);
    if(slot){
        switch(slot->type){
        case 5:link=slot->data.table->link;break;
        case 7:link=reinterpret_cast<UserBlock*>(slot->data.bits)->link;break;
        }
    }
    if(!link || link==state->memory->types.data.table)result=0;
    else{
        Value* dest=state->top;
        dest->type=5;
        dest->data.table=link;
        ++state->top;
        result=1;
    }
    return result;
}

// Nil resets the link to the default table. The input is consumed even on a type mismatch.
int setScriptMetatable(State* state,int index)
{
    int ok=1;
    Value* slot=scriptSlot(state,index);
    Value* source;
    if(state->top[-1].type)source=state->top-1;
    else source=&state->memory->types;
    switch(slot->type){
    case 5:slot->data.table->link=source->data.table;break;
    case 7:reinterpret_cast<UserBlock*>(slot->data.bits)->link=source->data.table;break;
    default:ok=0;break;
    }
    --state->top;
    return ok;
}

// Only script closures have a writable environment at +16. Native callbacks are excluded.
int setScriptEnvironment(State* state,int index)
{
    int ok=0;
    Value* slot=scriptSlot(state,index);
    --state->top;
    if(slot->type==6){
        ScriptClosure* closure=reinterpret_cast<ScriptClosure*>(slot->data.bits);
        if(!reinterpret_cast<const Byte*>(closure)[6]){
            ok=1;
            closure->environment=*state->top;
        }
    }
    return ok;
}

// The helper replaces the previous key in place and appends the value on success.
int advanceScriptKey(State* state,int index)
{
    Value* slot=scriptSlot(state,index);
    int ok=nextScriptKey(state,slot->data.table,state->top-1);
    if(ok)++state->top;
    else --state->top;
    return ok;
}

// The VM owns the header. The caller receives the first payload byte.
void* pushScriptUserBlock(State* state,U size)
{
    if(state->memory->used>=state->memory->threshold)stepScriptCollector(state);
    UserBlock* block=newScriptUserBlock(state,size);
    Value* dest=state->top;
    dest->type=7;
    dest->data.bits=reinterpret_cast<U>(block);
    ++state->top;
    return block+1;
}

const char* pushScriptCapture(State* state,int index,int number)
{
    Value* src;
    const char* result=scriptCapture(state,index,number,&src);
    if(result){
        Value* dest=state->top;
        copySlot(dest,src);
        ++state->top;
    }
    return result;
}

const char* setScriptCapture(State* state,int index,int number)
{
    Value* dest;
    const char* result=scriptCapture(state,index,number,&dest);
    if(result){
        Value* src=--state->top;
        copySlot(dest,src);
    }
    return result;
}
}
}
