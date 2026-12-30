struct E { char pad[24]; int field; };
extern "C" {
extern E gArray[];
extern unsigned short gCount;
void someCall(E*, int*);
}
extern "C" void f(){
    unsigned short i = 1;
    for (; i < gCount; i++) {
        gArray[i].field = -1;
        someCall(&gArray[i], &gArray[i].field);
    }
}
