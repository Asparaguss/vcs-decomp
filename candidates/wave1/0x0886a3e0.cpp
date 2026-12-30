extern "C" {
extern volatile float gF1, gF2, gF3;
extern char gData1[];
extern char gData2[];
extern char gData3[];
extern int gZero;
extern char gObj1[8];
extern char gObj2[8];
void initA(void*);
void initB(void*, int, int, void*);
void initC(void*);
}
extern "C" void f(){
    gF1 = 0.0f;
    gF2 = 0.0f;
    gF3 = 0.0f;
    initA(gData1);
    initB(gData2, 16, 4, gData3);
    initC(&gObj1);
    gZero = 0;
    initC(&gObj2);
}
