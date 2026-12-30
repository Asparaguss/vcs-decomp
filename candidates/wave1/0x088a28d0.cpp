extern "C" {
float randomFraction();
float interpolate(float from,float to){
    float low=from;
    float high=to;
    float t=randomFraction();
    return low+(high-low)*t;
}
}
