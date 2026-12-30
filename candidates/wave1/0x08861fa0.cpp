extern "C" {

struct E2 {
    int a;
    int b;
};

void remove_8861fa0(E2* e, int h) {
    for (unsigned short i = 0; i < 6; i++) {
        if (e[i].a == h) {
            e[i].a = -1;
            e[i].b = 0;
        }
    }
}

}
