extern "C" {

struct E2 {
    int a;
    int b;
};

void reset_8861df8(E2* e) {
    for (unsigned short i = 0; i < 6; i++) {
        e[i].a = -1;
        e[i].b = 0;
    }
}

}
