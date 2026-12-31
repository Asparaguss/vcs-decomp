extern "C" {
extern unsigned char g540[8];
int func_088ca540()
{
    int k = 0;
    int n = 0;
    for (int i = 0; i < 5; i++)
        if (g540[k + i] == 1)
            n++;
    return n;
}
}
