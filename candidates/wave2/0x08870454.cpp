extern "C" {
void initGame_8870454();
void callB_8870454(void*, int);
void* callC_8870454(void*);
void callD_8870454(void*, void*, void*);
void callE_8870454(void*, void*);
void callF_8870454(void*, void*);
}
struct Game { char pad[16]; void* field16; };
struct Holder { char pad[4]; void* p; };
extern void* gGame;
extern char gObj2;
extern char gStatic3;
extern char gConst[16];
extern "C" void func_8870454()
{
    Game* g = (Game*)gGame;
    if (!g) { initGame_8870454(); g = (Game*)gGame; }
    callB_8870454(g->field16, 0);
    g = (Game*)gGame;
    if (!g) { initGame_8870454(); g = (Game*)gGame; }
    void* v = callC_8870454(&gObj2);
    Holder h;
    callD_8870454(&h, &gObj2, v);
    callE_8870454(g, &h);
    if (h.p != &gStatic3)
        callF_8870454(&gConst, h.p);
}
