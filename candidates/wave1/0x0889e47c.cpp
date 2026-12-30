// runLoadedScript - 0x889e47c (88 bytes)
// Runs a script chunk that has already been loaded; on a fresh state it first
// performs a protected call.  Note: the callee identifiers below are kept short
// on purpose - the original register allocation (state in s1, status in s0)
// depends on the callee symbol names.
struct State;
extern "C" int g(State*, int, int, int);
extern "C" void h(State*, int);
extern "C" int runLoadedScript(State* state, int status)
{
    if (status == 0) status = g(state, 0, -1, 0);
    h(state, status);
    return status;
}
