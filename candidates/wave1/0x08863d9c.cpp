extern "C" { extern float gScale; }
struct S { char pad[264]; float field; };
extern "C" int f(S* s){
    if (s->field <= gScale * 0.01f) return 1;
    return 0;
}
