typedef struct State State;
struct ErrorFrame {
    ErrorFrame* previous;
    char env[92];
    volatile int status;
};
struct State {
    char pad[80];
    ErrorFrame* errors;
};
extern "C" int setjmp(void*);
extern "C" int protectScript(State* s, int (*fn)(State*, void*), void* arg)
{
    ErrorFrame frame;
    frame.status = 0;
    frame.previous = s->errors;
    s->errors = &frame;
    if (setjmp(frame.env) != 0) {
    } else {
        fn(s, arg);
    }
    s->errors = frame.previous;
    return frame.status;
}
