typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Result_089101ac {
    float x;
    float y;
};
extern "C" Result_089101ac leaf_089101ac(U p1)
{
    Result_089101ac result;
    float component0 = ((const float*)((U)p1 + 1120))[0];
    float component1 = ((const float*)((U)p1 + 1120))[1];
    result.x = component0;
    result.y = component1;
    return result;
}
