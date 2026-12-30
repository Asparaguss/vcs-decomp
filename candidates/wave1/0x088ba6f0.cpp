struct S88ba6f0 { char pad[16]; float value; };
extern "C" void f_88ba6f0(S88ba6f0* self,float v){
    const float hi=1.0f;
    const float lo=0.0f;
    float t=v;
    t=(t<hi)?t:hi;
    t=(t>lo)?t:lo;
    self->value=t;
}
