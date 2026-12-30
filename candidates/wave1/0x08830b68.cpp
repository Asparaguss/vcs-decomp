// Forwards two 3-float vectors from memory to a 3D transform helper.
extern "C" void transform_08830b68(void*, float, float, float, float, float, float);

extern "C" void callTransform_08830b68(void* self, const float* a, const float* b)
{
    transform_08830b68(self, a[0], a[1], a[2], b[0], b[1], b[2]);
}
