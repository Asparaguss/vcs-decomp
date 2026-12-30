struct E { void* a; int b; int c; };
extern "C" {
extern E gArray[80];
void someCall(void*, int);
}
extern "C" void f(){
    unsigned short i = 0;
    for (; i < 80; i++) {
        E* e = &gArray[i];
        if (e->a) {
            someCall(e->a, e->c);
            e->a = 0;
            e->b = -1;
            e->c = -1;
        }
    }
}
