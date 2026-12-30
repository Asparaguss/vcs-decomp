extern "C" {
extern unsigned char g_initialized;
extern unsigned char g_flag2;
extern int g_log;
extern const char msg_a[];
extern const char msg_b[];
extern const char msg_c[];
void sub_0881b2c(void*, const char*);
int sub_08860324(int);
void sub_088606ec(int);
void sub_08860654(int, int);
void sub_088606a0(int, int);
void sub_0886f3fc();
int sub_088627dc();
struct Table { int x[2]; int y[2]; int a[28]; int b[28]; int c[28]; int d[28]; int e[28]; int f[28]; int g[28]; };
extern Table table_08809ea0;
struct State { char pad[6]; unsigned char f6; unsigned char f7; unsigned char f8; };

int init_08809ea0(State* self) {
    if (g_initialized) return 1;
    sub_0881b2c(&g_log, msg_a);
    sub_0881b2c(&g_log, msg_b);
    if (sub_08860324(0x200)) {
        sub_0881b2c(&g_log, msg_c);
        return 0;
    }
    sub_088606ec(4);
    sub_08860654(1, 0);
    sub_088606a0(0x1000, 0x1000);
    sub_0886f3fc();
    self->f6 = 0x7f;
    self->f7 = 0x7f;
    self->f8 = 0x7f;
    if (!sub_088627dc()) return 0;
    Table* t = &table_08809ea0;
    for (int i = 0; i < 2; ++i) { t->x[i] = 0; t->y[i] = 0; }
    for (int i = 0; i < 28; ++i) {
        t->a[i] = -1; t->d[i] = 0; t->b[i] = -1;
        t->e[i] = -1; t->f[i] = -1; t->g[i] = -1;
    }
    g_flag2 = 0;
    int r = 1;
    return r;
}
}
