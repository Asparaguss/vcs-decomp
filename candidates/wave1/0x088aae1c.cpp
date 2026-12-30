struct E { unsigned v; char p[124]; };
extern E t[4];
extern "C" void f_88aae1c() {
    int i = 0;
    E* p = t;
    for (; i < 4; i++) { *(unsigned*)p = 0; p = (E*)((char*)p + 128); }
}
