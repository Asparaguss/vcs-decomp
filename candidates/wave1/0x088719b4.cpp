typedef struct State State;
struct Global {
    char pad[40];
    int (*panic)(State*);
};
struct ErrorFrame {
    char pad[4];
    char env[92];
    volatile int status;
};
struct State {
    char pad0[16];
    Global* memory;
    char pad1[60];
    ErrorFrame* errors;
};
extern "C" void longjmp(void*, int);
extern "C" void exitProcess(int);
extern "C" void throwScriptStatus(State* s, int status)
{
    if (s->errors) {
        s->errors->status = status;
        longjmp(s->errors->env, 1);
    } else {
        s->memory->panic(s);
        exitProcess(1);
    }
}
