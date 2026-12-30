typedef unsigned int U; typedef unsigned char B;
extern "C" U gp_7660;
extern "C" void sub_204ae0(B* self);
extern "C" void leaf_0890730c(B* self)
{
    U t = ((U*)self)[432];
    ((float*)self)[485] = 0.0f;
    ((float*)self)[486] = 0.0f;
    float d0 = 0.0f, d1 = 0.0f;
    volatile float* p0 = &d0;
    volatile float* p1 = &d1;
    (void)p0; (void)p1;
    if (t < gp_7660) sub_204ae0(self);
}
