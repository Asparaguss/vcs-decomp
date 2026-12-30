typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
struct Result_08904c40 {
    float x;
    float y;
};
extern "C" Result_08904c40 leaf_08904c40(B* p1, B* p2)
{
    Result_08904c40 result;
    float component0 = ((const float*)p1)[0];
    float component1 = ((const float*)p2)[0];
    float component2 = ((const float*)p1)[1];
    float component3 = ((const float*)p2)[1];
    result.x = (component0 - component1);
    result.y = (component2 - component3);
    return result;
}
