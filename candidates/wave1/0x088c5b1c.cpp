extern unsigned g_data_088c5b1c[];
extern unsigned char g_time_088c5b1c;

extern "C" void updateTimer_088c5b1c()
{
    unsigned m = g_data_088c5b1c[6580] % 6 + 3;
    unsigned r = g_data_088c5b1c[6586] % m;
    if (r == 0)
        g_time_088c5b1c = (unsigned char)(g_data_088c5b1c[6581] % 60);
}
