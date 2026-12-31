extern "C" void callee_00264acc(void*, int, int);

struct Sub { char pad[64]; };
struct Node { char pad[20]; Sub* p; };
struct Self { char pad[86]; short idx; };

extern Node** g_table;

extern "C" void f_888fbe4(Self* self, int a1, int a2) {
    Node* node = g_table[self->idx];
    Sub* sub = node->p;
    sub->pad[53] = 0;
    callee_00264acc(self, a1, a2);
}
