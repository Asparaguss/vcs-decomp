extern "C" int lookup_5d4c(int, int*, int*);
extern int table_880a680[];
extern "C" void set_880a680(int unused, int arg)
{
    int bit;
    int idx = 0;
    if (lookup_5d4c(arg, &bit, &idx)) {
        table_880a680[idx + 2] |= 1 << bit;
    }
}
