typedef unsigned U;
struct Value { int type; union { float number; U bits; void* table; } data; };
struct State { char pad0[8]; Value* top; char pad1[12]; Value* last; };
extern "C" U stringBytes(const char*);
extern "C" void* internScriptKey(State*,const char*,U);
extern "C" void growScriptStack(State*,int);
struct StackOps {
    static inline int stackRoom(State* state)
    {
        return reinterpret_cast<const char*>(state->last)-reinterpret_cast<const char*>(state->top);
    }
    static inline void ensureStack(State* state,int count)
    {
        if(stackRoom(state)<=count*int(sizeof(Value)))growScriptStack(state,count);
    }
    static inline void raiseTop(State* state)
    {
        ensureStack(state,1);
        ++state->top;
    }
};

// Pushes an interned string value and keeps room for another slot.
extern "C" void pushScriptString(State* state,const char* text)
{
    {
        Value* slot=state->top;
        slot->type=4;
        slot->data.bits=reinterpret_cast<U>(internScriptKey(state,text,stringBytes(text)));
    }
    StackOps::raiseTop(state);
}
