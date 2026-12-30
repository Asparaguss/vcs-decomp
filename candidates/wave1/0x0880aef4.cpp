extern int g1_880aef4, g2_880aef4;
extern float g3_880aef4, g4_880aef4, g5_880aef4;
extern "C" void sub_5dbc(void*);
extern "C" void sub_35c680(void*);

extern "C" void f_880aef4()
{
    sub_5dbc(&g1_880aef4);
    sub_35c680(&g2_880aef4);
    float c = g3_880aef4;
    g4_880aef4 = (1.0f - c) / 3.0f;
    g5_880aef4 = (1.0f - c) / 12.0f;
}
