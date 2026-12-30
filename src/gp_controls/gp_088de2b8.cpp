typedef unsigned int U; typedef unsigned char B; typedef unsigned short H;
extern "C" {
extern float D_08bb350c;
extern float D_08bb3510;
extern float D_08bb3514;
extern float D_08bb3518;
extern short partConditionA;
extern short partConditionB;
}
extern "C" float leaf_088de2b8(const void* p0, const short* p1, const short* p2)
{
    return D_08bb350c * p1[partConditionA]
         + D_08bb3514 * p2[partConditionA]
         + D_08bb3510 * p1[partConditionB]
         + D_08bb3518 * p2[partConditionB];
}
