#include "script_state.hpp"
namespace clean_script_state {
extern "C" State* allocateScriptState(State* owner){
    State* state=static_cast<State*>(reallocateVector(owner,0,0,sizeof(State)));
    if(!state)return 0;
    return state;
}
extern "C" void freeScriptState(State* owner,State* state){
    reallocateVector(owner,state,sizeof(State),0);
}
extern "C" void allocateScriptStack(State* s,State* owner){
    // Reserve 45 values and eight call frames, leaving six values above last.
    s->stack=static_cast<Value*>(reallocateVector(owner,0,0,45*sizeof(Value)));
    s->slotCount=45;
    s->top=s->stack;
    s->last=s->stack+s->slotCount-6;
    s->frames=static_cast<Frame*>(reallocateVector(owner,0,0,8*sizeof(Frame)));
    s->current=s->frames;
    s->current->state=1;
    (s->top++)->type=0;
    Value* base=s->top;
    s->base=base;
    s->current->base=base;
    s->current->limit=base+20;
    s->frameCount=8;
    s->end=s->frames+s->frameCount;
}
extern "C" void freeScriptStack(State* owner,State* state){
    reallocateVector(owner,state->frames,state->frameCount*sizeof(Frame),0);
    reallocateVector(owner,state->stack,state->slotCount*sizeof(Value),0);
}
inline void setTable(Value* value,State* s,int n,int size){
    value->type=5;
    value->data.table=newScriptTable(s,n,size);
}
extern "C" void bootstrapScript(State* state,void*){
    Global* g=static_cast<Global*>(reallocateVector(0,0,0,sizeof(Global)));
    if(!g)throwScriptStatus(state,4);
    state->memory=g;
    g->main=state;
    g->threshold=0;
    g->nameCapacity=0;
    g->usedNames=0;
    g->names=0;
    state->memory->types.type=0;
    state->memory->registry.type=0;
    g->buffer=0;
    g->bufferBytes=0;
    g->panic=scriptPanic;
    g->objects=0;
    g->gray=0;
    g->pending=0;
    Value* values=g->values;
    values[0].type=0;
    values[1].type=0;
    values[2].type=0;
    // Allocations before the state has a memory record used a null owner.
    g->used=sizeof(State)+sizeof(Global);
    allocateScriptStack(state,state);
    state->memory->types.type=5;
    setTable(&state->memory->types,state,0,0);
    Table* types=state->memory->types.data.table;
    types->link=types;
    Value* globals=&state->globals;
    globals->type=5;
    globals->data.table=newScriptTable(state,0,4);
    setTable(&state->memory->registry,state,4,4);
    resizeScriptNames(state,32);
    initializeScriptMeta(state);
    initializeScriptLexer(state);
    internScriptKey(state,noScriptMemory,17)->flags|=16;
    g->threshold=state->memory->used*4;
}
extern "C" void clearScriptState(State* s){
    s->stack=0;
    s->slotCount=0;
    s->errors=0;
    s->hook=0;
    s->mask=0;
    s->status=0;
    s->hookBase=0;
    s->enabled=1;
    s->hookCount=0;
    s->open=0;
    s->frameCount=0;
    s->depth=0;
    s->current=0;
    s->frames=0;
    s->errorFunction=0;
    s->globals.type=0;
}
extern "C" void releaseScriptState(State* s){
    closeScriptValues(s,s->stack);
    if(s->memory){
        collectScriptObjects(s,1);
        freeScriptNames(s);
        s->memory->buffer=reallocateVector(s,s->memory->buffer,s->memory->bufferBytes,0);
        s->memory->bufferBytes=0;
    }
    freeScriptStack(s,s);
    if(s->memory)reallocateVector(0,s->memory,sizeof(Global),0);
    freeScriptState(0,s);
}
extern "C" void releaseScriptThread(State* owner,State* s){
    closeScriptValues(s,s->stack);
    freeScriptStack(owner,s);
    freeScriptState(owner,s);
}
extern "C" State* openScriptState(){
    State* s=allocateScriptState(0);
    if(s){
        s->kind=8;
        s->marks=0;
        s->cleanup=0;
        s->next=0;
        clearScriptState(s);
        s->memory=0;
        if(protectScript(s,bootstrapScript,0)){
            releaseScriptState(s);
            s=0;
        }
    }
    return s;
}
extern "C" void finishScriptCleanup(State* s,void*){
    runScriptFinalizers(s);
}
extern "C" void closeScriptState(State* s){
    s=s->memory->main;
    closeScriptValues(s,s->stack);
    prepareFinalizers(s);
    s->errorFunction=0;
    do{
        s->current=s->frames;
        s->base=s->top=s->current->base;
        s->depth=0;
    }while(protectScript(s,finishScriptCleanup,0));
    releaseScriptState(s);
}
}
