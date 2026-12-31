// Selects the timed transition variant based on the entry state flags.
extern "C" void resetState_0890562c(void* self, void* entry);
extern "C" void startState_08905744(void* self, void* entry);
extern "C" void* createTimer_08905824(void* entry, void* owner, int a, int b, float duration);
extern "C" void registerTimer_08905824(void* target, void (*callback)(void*, void*), void* entry);
extern "C" void copyTransform_08905824(void* dst, void* src, int count, float a, float b);
extern float g_timerDelay_08905824;
extern char g_transform_08905824[4];

extern "C" void startState_08905824(void* self, void* entry)
{
    void* e = entry;
    if (*(int*)((char*)e + 2228) != 0x2c) {
        resetState_0890562c(self, entry);
        return;
    }
    unsigned int flags = *(unsigned int*)((char*)e + 472);
    if ((flags & 0x700u) != 0x100u) {
        createTimer_08905824(e, *(void**)((char*)e + 80), 0x3c, 0x105, 10.0f);
        registerTimer_08905824(self, resetState_0890562c, e);
        return;
    }
    flags = (flags & ~0x700u) | 0x200u;
    *(unsigned int*)((char*)e + 472) = flags;
    unsigned int flags456 = *(unsigned int*)((char*)e + 456);
    *(unsigned int*)((char*)e + 456) = flags456 & ~1u;
    *(float*)((char*)self + 36) = -1000.0f;
    void* timer = createTimer_08905824(e, *(void**)((char*)e + 80), 0x3c, 0x102, 1000.0f);
    *(float*)((char*)timer + 44) = g_timerDelay_08905824;
    registerTimer_08905824(timer, startState_08905744, e);
    copyTransform_08905824(g_transform_08905824, *(void**)((char*)e + 96), 0x18, 0.0f, 1.0f);
}
