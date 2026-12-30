typedef unsigned U;
typedef unsigned short U16;
struct Value { int type; union { float number; U bits; void* table; } data; };
struct Frame { Value* base; Value* limit; U state; U fields[3]; };
struct State;
struct Global { U reserved[15]; };
struct State {
    State* next;
    unsigned char kind, marks;
    char pad0[2];
    Value* top;
    Value* base;
    Global* memory;
    Frame* current;
    Value* last;
    Value* stack;
    int slotCount;
    Frame* end;
    Frame* frames;
    U16 frameCount, depth;
    unsigned char status, enabled, mask;
    char pad1;
    U hookBase, hookCount, hook;
    Value globals;
    U open, cleanup, errors, errorFunction;
};
extern "C" void* reallocateVector(State* s, void* p, U oldSize, U newSize);
extern "C" void resizeScriptFrames(State* state, int newCount)
{
    Frame* old = state->frames;
    int oldBytes = state->frameCount * sizeof(Frame);
    int newBytes = newCount * sizeof(Frame);
    Frame* frames = (Frame*)reallocateVector(state, old, oldBytes, newBytes);
    int current = state->current - old;
    state->frameCount = newCount;
    state->frames = frames;
    state->end = frames + state->frameCount;
    state->current = frames + current;
}
