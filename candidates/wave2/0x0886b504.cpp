typedef unsigned U;
typedef unsigned char Byte;
struct State;
struct Table { U reserved[2]; Table* link; };
struct Frame { void *base,*limit; U state,fields[3]; };
struct Value { int type; union { float number; U bits; Table* table; } data; };
struct Global {
    U names,usedNames,nameCapacity,objects,gray,pending;
    void* buffer;
    U bufferBytes,threshold,used;
    int (*panic)(State*);
    Value registry,types;
    State* main;
    Value values[3];
    U reserved[15];
};
struct State {
    State* next;
    Byte kind,marks;
    Value *top,*base;
    Global* memory;
    Frame* current;
    Value *last,*stack;
    int slotCount;
    Frame *end,*frames;
    unsigned short frameCount,depth;
    Byte status,enabled,mask;
    U hookBase,hookCount,hook;
    Value globals;
    U open,cleanup,errors,errorFunction;
};
extern "C" {
State* allocateScriptState(State*);
void attachScriptState(State*,State*,int);
void clearScriptState(State*);
void allocateScriptStack(State*,State*);
}
extern "C" State* createScriptThread(State* owner){
    State* state=allocateScriptState(owner);
    {
        State* o=owner;
        attachScriptState(o,state,8);
    }
    clearScriptState(state);
    state->memory=owner->memory;
    allocateScriptStack(state,owner);
    Value* d=&state->globals; Value* s=&owner->globals; d->type=s->type; d->data=s->data;
    return state;
}
