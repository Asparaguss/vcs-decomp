#ifndef CLEAN_SCRIPT_STATE_HPP
#define CLEAN_SCRIPT_STATE_HPP
namespace clean_script_state {
typedef unsigned U;
typedef unsigned char Byte;
struct State;
struct Table { U reserved[2]; Table* link; };
struct String { U reserved; Byte kind,flags; };
struct Value { int type; union { float number; U bits; Table* table; } data; };
struct Frame {
    Value *base,*limit;
    U state,fields[3];
};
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
typedef char Layout[sizeof(State)==88&&sizeof(Global)==148&&sizeof(Frame)==24&&sizeof(Value)==8?1:-1];
extern "C" {
void* reallocateVector(State*,void*,U,U);
void throwScriptStatus(void*,int);
void closeScriptValues(State*,Value*);
void collectScriptObjects(State*,int);
void freeScriptNames(State*);
void finishScriptCleanup(State*,void*);
void runScriptFinalizers(State*);
void prepareFinalizers(State*);
void attachScriptState(State*,State*,int);
int protectScript(State*,void (*)(State*,void*),void*);
int scriptPanic(State*);
Table* newScriptTable(State*,int,int);
void resizeScriptNames(State*,int);
void initializeScriptMeta(State*);
void initializeScriptLexer(State*);
String* internScriptKey(State*,const char*,U);
extern const char noScriptMemory[];
State* allocateScriptState(State*);
void freeScriptState(State*,State*);
void allocateScriptStack(State*,State*);
void freeScriptStack(State*,State*);
void bootstrapScript(State*,void*);
void clearScriptState(State*);
void releaseScriptState(State*);
}
}
#endif
