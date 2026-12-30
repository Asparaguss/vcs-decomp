extern "C" {
int sub_10505c(void*);
void* sub_495d4(void*);
void sub_1049b8(void*, void*, int, int);

struct Node_8909180 {
    Node_8909180* next;
    char pad0[12];
    float f16;
    char pad1[16];
    float f36;
    char pad2[8];
    short kind;
};

struct Self_8909180 {
    char pad0[80];
    void* field80;
    char pad1[468 - 84];
    int field468;
    char pad2[2228 - 472];
    int state;
};

void f_8909180(Self_8909180* self)
{
    if (self->state == 0x3d) return;
    sub_10505c(self);
    void* p = self->field80;
    Node_8909180* n = *(Node_8909180**)(*(void**)((char*)p + 24));
    while (n) {
        n->f36 = -1000.0f;
        n = n->next;
    }
    Node_8909180* node = (Node_8909180*)sub_495d4(self->field80);
    int found = 0;
    if (node) {
        do {
            if (node->kind == 6) {
                found = 1;
                node->f16 = 1.0f;
                node->f36 = 1.0f;
                break;
            }
            node = node->next;
        } while (node);
    }
    if (!found) {
        sub_1049b8(self, self->field80, 0, 6);
    }
    self->field468 = (self->field468 & 0xc7ffffff) | 0x20000000;
}
}
