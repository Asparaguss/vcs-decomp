extern "C" {

struct Entry {
    int handle;
    unsigned char flag;
};
struct Container {
    Entry entries[50];
    unsigned char count;
};

int find_8861cf0(Container* c, int handle, unsigned char flag) {
    unsigned short i = 0;
    Entry* p = c->entries;
    while (i < 50) {
        if (p->flag == flag && p->handle == handle)
            return 1;
        i++;
        p++;
    }
    return 0;
}

}
