extern "C" {
float angleFromSlope(float,float);
struct SlopeData { char pad[16]; float a; float b; };
float slopeAngle(SlopeData* p){
    float x=-p->a;
    float y=p->b;
    if(x!=0.0f||y!=0.0f) return angleFromSlope(x,y);
    return 0.0f;
}
}
