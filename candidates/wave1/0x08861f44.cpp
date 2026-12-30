extern "C" {

struct E {
    int handle;
    int b;
};

void func_8861f44(E* e, int h) {
    unsigned short i = 0;
    do { i++; } while (i < 6);
    i = 0;
    while (i < 6 && e[i].handle >= 0) i++;
    e[i].handle = h;
    e[i].b = 0;
}

}
