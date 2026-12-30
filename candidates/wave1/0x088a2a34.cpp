extern int g_target[4];
extern "C" void callee_02faf48(void*, int);
extern "C" void callee_02fb300(void*, int);
extern "C" void callee_02fb2e0(void*);
extern "C" void f_88a2a34(void* self, unsigned flags) {
    if (self) {
        *(int**)((char*)self + 92) = g_target;
        callee_02faf48((char*)self + 1120, 2);
        callee_02fb300(self, 0);
        if (flags & 1) callee_02fb2e0(self);
    }
}
