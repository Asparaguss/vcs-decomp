extern "C" {
void sub_103f9c(void*, int);
void sub_23cc70(void*);
void sub_10416c(void*, int);
void f_890849c(char* self)
{
    short i = 0;
    sub_103f9c(self, -1);
    for (; i < 10; i++) {
        sub_23cc70(self + i * 28 + 1396);
    }
    sub_10416c(self, 0);
}
}
