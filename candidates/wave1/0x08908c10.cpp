extern "C" {
void sub_117a8c(void*, void*, int*, int*);
void sub_694bc(void*, int);

void f_8908c10(void* self, void* target, int value)
{
    int a = value;
    int b = 0;
    sub_117a8c(self, target, &b, &a);
    sub_694bc(target, a);
}
}
