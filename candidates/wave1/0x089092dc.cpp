typedef unsigned U;

extern "C" {
extern int g_089092dc_limit;

struct S_089092dc {
    char pad[0x6c8];
    U f6c8;
};

void f_089092dc(S_089092dc* self, U delta)
{
    if (self->f6c8 < g_089092dc_limit) {
        self->f6c8 = g_089092dc_limit + delta;
    }
}
}
