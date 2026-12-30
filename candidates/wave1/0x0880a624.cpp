extern "C" int lookup_5d4c(int, int*, int*);
extern int table_880a624[];
extern "C" void set_880a624(int unused, int arg)
{
    int bit;
    int idx = 0;
    if (lookup_5d4c(arg, &bit, &idx)) {
        table_880a624[idx] |= 1 << bit;
    }
}
