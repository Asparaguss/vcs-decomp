struct S { char pad[612]; unsigned char f612; signed char f613; };
extern "C" {
extern int gA;
extern int gB;
void someFunc(S*);
}
extern "C" void f(S* s){
    if (s && s->f612 == 2) {
        s->f613 &= ~8;
        someFunc(s);
        s->f612 = 1;
        gA = gA + 1;
        gB = gB - 1;
    }
}
