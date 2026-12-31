extern "C" {

struct Entry {
    int handle;
    unsigned char flag;
};
struct Container {
    Entry entries[50];
    unsigned char count;
};
extern Entry* sub_5dbfc(Container*, int);

void add_8861c90(Container* c, int handle, unsigned char flag, int p) {
    Entry* e = sub_5dbfc(c, p);
    if (e) {
        e->handle = handle;
        e->flag = flag;
        c->count++;
    }
}

}
