struct Axes { float x, y, z; };
extern "C" void callee_00262e08(void*, float, float, float, float, float, float);
extern "C" void f_88a295c(void* self, const Axes* a, const Axes* b) {
    callee_00262e08(self, a->x, a->y, a->z, b->x, b->y, b->z);
}
