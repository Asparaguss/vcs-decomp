struct E { unsigned v; char p[124]; };
extern E t[4];
extern "C" void callee_88aaf5c(E*);
extern "C" void f_88aaf5c() {
    int i = 0;
    E* p = t;
    for (; i < 4; i++) { if (p->v) callee_88aaf5c(p); p = (E*)((char*)p + 128); }
}
