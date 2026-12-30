extern int table_880a584[];
extern "C" void set_880a584(int unused, int idx, int val)
{
    int v = val;
    if ((unsigned)v >= 127u) v = 127;
    table_880a584[idx + 144] = v;
}
