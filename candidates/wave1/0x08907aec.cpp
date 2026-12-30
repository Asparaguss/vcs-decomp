typedef unsigned int U; typedef unsigned char B;
typedef int Quad __attribute__((mode(V4SF)));
extern "C" int sub_102de4(B* self);
extern "C" void sub_5ba28(B* self, float, float, float);
extern "C" void sub_5c094(B* self, float, float, float);
extern "C" void leaf_08907aec(B* self)
{
    if (!sub_102de4(self)) return;
    float f = ((float*)self)[564];
    volatile Quad p = *(const Quad*)(self+48);
    sub_5ba28(self, 0.0f, 0.0f, f);
    sub_5c094(self, ((float*)&p)[0], ((float*)&p)[1], ((float*)&p)[2]);
}
