struct S { char pad[1416]; float arr[9]; };
extern "C" int f(S* s)
{
    float best = s->arr[0];
    int idx = 0;
    for (unsigned i = 1; i < 9; ++i) {
        if (!(s->arr[i] <= best)) {
            best = s->arr[i];
            idx = i;
        }
    }
    return idx;
}
