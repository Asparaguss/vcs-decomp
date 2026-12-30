extern "C" {

struct Entry {
    int handle;
    unsigned char flag;
};

struct Container {
    Entry entries[50];
    unsigned char count;
};

void reset_8861c5c(Container* c) {
    c->count = 0;
    for (unsigned short i = 0; i < 50; i++) {
        c->entries[i].flag = 0;
        c->entries[i].handle = 0;
    }
}

}
