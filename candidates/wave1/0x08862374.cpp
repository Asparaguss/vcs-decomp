extern "C" {

struct E3 {
    int handle;
    char pad0[12];
    char vec[16];
    int b;
    float c;
    int d;
    unsigned char f44;
};

int find_8862374(E3* e, int h) {
    for (unsigned short i = 0; i < 16; i++) {
        if (e[i].handle == h) {
            if (e[i].f44 != 0) return 1;
            return 0;
        }
    }
    return 0;
}

}
