// Starts a timed state transition and registers a reset callback on success.
extern "C" void resetState_0890562c(void* self, void* entry);
extern "C" void startTimer_08905684(void* entry, int mode);
extern "C" void* createTimer_08905684(void* entry, void* owner, int a, int b, float duration);
extern "C" void registerTimer_08905684(void* timer, void (*callback)(void*, void*), void* entry);
extern float g_timerDelay_08905684;

extern "C" void startState_08905684(void* self, void* entry)
{
    void* e = entry;
    if (*(int*)((char*)e + 2228) != 0x2c) {
        resetState_0890562c(self, entry);
        return;
    }
    startTimer_08905684(e, 0xa);
    *(float*)((char*)self + 36) = -1000.0f;
    void* timer = createTimer_08905684(e, *(void**)((char*)e + 80), 0x3c, 0x104, 1000.0f);
    registerTimer_08905684(timer, resetState_0890562c, entry);
    *(float*)((char*)timer + 44) = g_timerDelay_08905684;
    unsigned int flags = *(unsigned int*)((char*)e + 472);
    flags = (flags & ~0x700u) | 0x400u;
    *(unsigned int*)((char*)e + 472) = flags;
}
