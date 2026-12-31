extern "C" {
extern char gInitData[];
extern void gInitFunc();
void initSomething(void*, int, int, void*, int, int);
}
extern "C" void f(){
    initSomething(gInitData, 0x10, 4, (void*)gInitFunc, 0, 0);
}
