typedef unsigned int U;
struct State { char pad0[24]; void* current; void* base; U capacity; };
extern "C" void* reallocateArray(State* state, void* oldPtr, U oldBytes, U newBytes);
extern "C" void notifyResized(State* state, void* oldPtr);
extern "C" void resizeScriptFrames(State* state, int newCapacity)
{
    void* oldBase = state->base;
    void* data = reallocateArray(state, oldBase, state->capacity << 3, newCapacity << 3);
    state->base = data;
    state->capacity = newCapacity;
    state->current = (char*)data + state->capacity * 8 - 48;
    notifyResized(state, oldBase);
}
