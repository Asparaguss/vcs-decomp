extern "C" {

struct E2 {
    int a;
    unsigned int b;
};

int check_8861fe0(E2* e, int h) {
    for (unsigned short i = 0; i < 6; i++) {
        if (e[i].a == h) {
            if (e[i].b >= 1001u) return 1;
            return 0;
        }
    }
    return 0;
}

}
