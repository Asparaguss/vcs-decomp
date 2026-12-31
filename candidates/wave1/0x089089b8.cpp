extern "C" {
extern void* g_89089b8_service;
void initService_089089b8();
void sub_104a2c(void*, void*, int, int);
void sub_117a8c(void*, void*, int*, int*);
void sub_13a914(void*, void*, int, int);

void f_89089b8(void* self, void* target, int x, int y)
{
    sub_104a2c(self, target, x, y);
    sub_117a8c(self, target, &x, &y);
    if (!g_89089b8_service) initService_089089b8();
    sub_13a914(g_89089b8_service, target, x, y);
}
}
