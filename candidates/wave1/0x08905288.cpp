// Walks a singly-linked list and stamps nodes whose derived slot index falls
// inside the current range with a sentinel time. A shared global context must
// be initialised before use.
struct Block { char pad[316]; int value; };
extern "C" void ensureGlobal_08905288(void);
extern "C" void* lookupGlobal_08905288(void*, void*);
extern "C" void* pickNode_08905288(void*);
extern void* g_current_08905288;
extern "C" void updateNodes_08905288(void* p, void* a)
{
    if (!g_current_08905288) ensureGlobal_08905288();
    void* range = lookupGlobal_08905288(g_current_08905288, a);
    void* node = pickNode_08905288(p);
    while (node) {
        int field = *(int*)((char*)node + 32);
        if (!g_current_08905288) ensureGlobal_08905288();
        char* base = *(char**)((char*)g_current_08905288 + 8);
        int slot = (field - ((Block*)(base + 0x10000))->value) / 40;
        int low = *(int*)((char*)range + 24);
        if (!(slot < low) && slot < low + *(int*)((char*)range + 28))
            *(float*)((char*)node + 36) = -1000.0f;
        node = *(void**)node;
    }
}
