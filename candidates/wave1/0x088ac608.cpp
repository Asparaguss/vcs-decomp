struct E_88ac608 { unsigned v; char pad[76]; };
extern E_88ac608 t_88ac608[16];
extern "C" void f_88ac608() {
    for (int i = 0; i < 16; ++i)
        t_88ac608[i].v = 0;
}
