typedef unsigned U;
typedef unsigned char Byte;

struct Service {
    U prefix[2];
    signed char flags;
    Byte gap[3];
    void* labels[3];
    void* entries[3];
    void* raw[2];
    U field2c;
    U field30;
    U field34;
    int field38;
};

extern "C" {
int check_88b6f30(Service*);
void apply_8888928(void*, bool);
void apply_8888934(void*, int);
void refreshLists(Service*);
int f_88b5bec(Service*);
void rebuild_88b5bf8(Service*);
void finish_8b50a54(void*, int);
int check_88b65a4(Service*);
void reset_88b68f4(Service*);
extern bool g88b5a64_flag;
extern void* g88b5a64_ptr;
extern char g88b5a64_tag[16];
}
extern "C" int updateLists_88b5a64(Service* self) {
    int ret = 0;
    int state = check_88b6f30(self);
    if (state != ((unsigned)(self->flags & 2) >> 1) || g88b5a64_flag) {
        g88b5a64_flag = false;
        self->flags = (self->flags & ~2) | ((state & 1) << 1);
        apply_8888928(g88b5a64_tag, (self->flags & 2) != 0);
        if (state) {
            refreshLists(self);
        } else {
            int result = f_88b5bec(self);
            rebuild_88b5bf8(self);
            if (result) apply_8888934(g88b5a64_tag, 0);
        }
        if (g88b5a64_ptr) finish_8b50a54(g88b5a64_ptr, state);
    }
    if (self->flags & 4) {
        if (!check_88b65a4(self)) rebuild_88b5bf8(self);
        self->flags &= ~4;
    }
    if (f_88b5bec(self) && self->field38 == -1) reset_88b68f4(self);
    self->field38 = 0;
    return ret;
}
