extern int A_88aa800;
extern int B_88aa800;
extern int D_88aa800;
extern int Gc_88aa800;
extern int Ge_88aa800;
extern int Gf_88aa800;
extern int Gg_88aa800;
extern "C" int f0_88aa800(int*);
extern "C" void f1_88aa800();
extern "C" void f2_88aa800(int);
extern "C" int* f3_88aa800(int*, int);
extern "C" void f4_88aa800(int);
extern "C" void f_88aa800() {
    int s0 = f0_88aa800(&A_88aa800);
    f1_88aa800();
    f2_88aa800(s0);
    int* p = f3_88aa800(&B_88aa800, 0);
    Gc_88aa800 = (int)p;
    Ge_88aa800 = p[0];
    p = f3_88aa800(&D_88aa800, 0);
    Gf_88aa800 = (int)p;
    Gg_88aa800 = p[0];
    f4_88aa800(Gg_88aa800);
}
