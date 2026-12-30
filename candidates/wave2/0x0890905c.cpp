extern "C" {
typedef unsigned char B;
extern long long g_890905c_base;
extern int g_890905c_scale;
void sub_df4ec(void*);
void sub_104d60(void*, int);
void sub_107e50(void*, int);
void sub_104e78(void*, int);
unsigned int sub_31c934();
long long sub_35ce5c(long long, long long);
struct Self_890905c {
    char pad0[2228];
    int state;
    int gap2232;
    int field2236;
    int field2240;
};
void f_890905c(Self_890905c* self)
{
    if ((B)(self->state == 0x3a || self->state == 0x39)) return;
    if (self->state != 1 && self->state != 0x15 && self->state != 9) {
        if (self->state == 0x16) sub_df4ec(self);
        sub_104d60(self, 1);
        sub_107e50(self, 1);
        sub_104e78(self, 0);
    }
    if (self->field2236 == 0) {
        unsigned int v = sub_31c934();
        long long base = g_890905c_base;
        long long r = sub_35ce5c((long long)v, base);
        self->field2240 = g_890905c_scale + (int)((r >> 31) + base);
    }
}
}
