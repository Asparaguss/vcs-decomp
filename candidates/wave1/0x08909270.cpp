extern "C" {
int sub_102de4(void*, int);
void sub_204730(void*);
void sub_104d60(void*, int);
void sub_105a64(void*, int, int, int, int);

void f_8909270(void* self, int value)
{
    void* p = self;
    int v = value;
    if (!sub_102de4(p, v)) return;
    sub_204730(p);
    sub_104d60(p, 2);
    sub_105a64(p, v, 0, 0, 0);
}
}
