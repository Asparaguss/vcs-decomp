extern int table_880a5b4[];
extern "C" void set_880a5b4(int unused, int idx, unsigned val)
{
    if (val > 0xabe0u) val = 0xabe0u;
    table_880a5b4[idx + 116] = val;
}
