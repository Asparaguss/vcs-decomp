typedef unsigned U;
struct Value { int type; U bits; };
struct Global { char pad0[32]; U threshold; U used; };
struct State {
    char pad0[8];
    Value* top;
    char pad1[4];
    Global* memory;
    char pad2[4];
    Value* last;
    char pad3[36];
    Value globals;
};
struct Buffer { void* data; U bytes; };
struct Ctx { void* field0; void* field4; U field8; int fieldC; };
struct Prototype;
struct Closure { char pad[12]; Prototype* proto; };
extern "C" {
void stepScriptCollector(State*);
Prototype* loadBinaryChunk(State*, void*, void*);
Prototype* parseText(State*, void*, void*);
Closure* createClosure(State*, int, Value*);
void growScriptStack(State*, int);
}
static inline __attribute__((section(".data"))) int stackRoom(State* state)
{
    return (char*)state->last - (char*)state->top;
}
static inline __attribute__((section(".data"))) void ensureStack(State* state, int count)
{
    if (stackRoom(state) <= count * 8) growScriptStack(state, count);
}
static inline __attribute__((section(".data"))) void raiseTop(State* state)
{
    ensureStack(state, 1);
    ++state->top;
}
extern "C" void sub_08872a24(State* state, void* data)
{
    if (state->memory->used >= state->memory->threshold) stepScriptCollector(state);
    Ctx* ctx = (Ctx*)data;
    Prototype* proto = ctx->fieldC ? loadBinaryChunk(state, ctx->field0, &ctx->field4) : parseText(state, ctx->field0, &ctx->field4);
    Closure* closure = createClosure(state, 0, &state->globals);
    closure->proto = proto;
    Value* top = state->top;
    top->type = 6;
    top->bits = (U)closure;
    raiseTop(state);
}
