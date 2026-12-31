struct E_88ab6bc { char pad[80]; void* f80; char pad2[60]; };
extern E_88ab6bc t_88ab6bc[32];
extern "C" void callee_88ab6bc(E_88ab6bc*);
extern "C" void f_88ab6bc() {
    for (int i = 0; i < 32; ++i)
        if (t_88ab6bc[i].f80) callee_88ab6bc(&t_88ab6bc[i]);
}
