typedef unsigned U;
struct State { char pad0[8]; void* top; char pad1[16]; void* stack; };
struct Ctx { void* field0; void* field4; void* field8; void* fieldC; int result; };
extern "C" {
int protectScript(State*, void (*)(State*,void*), void*);
void* reallocateVector(State*, void*, U, U);
void sub_08872a24(State*, void*);
void sub_088718cc(State*, int, void*);
}
extern "C" int sub_08872afc(State* state, void* a1, void* a2){
    Ctx ctx;
    int count = (char*)state->top - (char*)state->stack;
    ctx.field0 = a1;
    ctx.fieldC = a2;
    ctx.field4 = 0;
    ctx.field8 = 0;
    ctx.result = protectScript(state, sub_08872a24, &ctx);
    ctx.field4 = reallocateVector(state, ctx.field4, (U)ctx.field8, 0);
    ctx.field8 = 0;
    if (ctx.result) { int r = ctx.result; ctx.result = r; sub_088718cc(state, ctx.result, (char*)state->stack + count); }
    return ctx.result;
}
