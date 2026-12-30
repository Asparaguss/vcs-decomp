struct P {
    char pad0[72];
    int f72;
    char pad1[604];
    int f680;
    char pad2[216];
    void* f900;
};
struct D {
    short off;
    short pad2;
    void (*fn)(void*, int);
};
struct S {
    char pad0[72];
    int f72;
    int f76;
    char pad1[12];
    int f92;
    char pad2[1056];
    P* p;
    char pad3[204];
    int f1360;
};
extern "C" {
int checkPed(S*);
int condP(P*);
void clearP(P*, int);
void setPedState(S*, int);
void finalizePed(S*);
void destroyPed(S*);
}
extern "C" void removePed(S* s){
    if (s) {
        if (checkPed(s)) {
            P* p = s->p;
            if (p && p->f900 == s) {
                p->f72 = (p->f72 & ~0x1f0) | 0x40;
                P* p2 = s->p;
                if (p2->f680 == 5) p2->f680 = 1;
                if (s->f1360 == 6) {
                    if (condP(s->p)) clearP(s->p, 0);
                }
            }
            setPedState(s, 1);
        }
        finalizePed(s);
        bool flag = (s->f72 & 0x800) || (s->f76 & 0x800);
        if (!flag) destroyPed(s);
        if (s) {
            int arg = 3;
            D* d = (D*)(s->f92 + 24);
            d->fn((char*)s + d->off, arg);
        }
    }
}
