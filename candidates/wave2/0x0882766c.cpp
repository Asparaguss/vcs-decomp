typedef unsigned char B;
extern B table_0834b00[];
extern float table_083867b8[];
extern float table_0834a50[];
void clearRecords_0882766c(){
    B* clear = table_0834b00;
    float* src = table_083867b8;
    float* dst = table_0834a50;
    for(int i = 0; i < 45; ++i) clear[i*128 + 125] = 0;
    unsigned j = 0;
    float* p0 = src;
    float* p2 = p0 + 2;
    float* p4 = p0 + 4;
    float* p1 = p0 + 1;
    float* p3 = p0 + 3;
    float* p5 = p0 + 5;
    float* d1 = dst + 1;
    do {
        float a = (*p0 + *p2 + *p4) / 3.0f;
        float b = (*p1 + *p3 + *p5) / 3.0f;
        *dst = a;
        *d1 = b;
        p0 += 6; p2 += 6; p4 += 6; p1 += 6; p3 += 6; p5 += 6;
        dst += 2; d1 += 2;
        ++j;
    } while(j < 5);
}
