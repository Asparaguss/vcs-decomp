struct Entry { int f0; int f1; int f2; };
extern Entry* table;
extern "C" int getF2(int busy, int idx)
{
    return table[idx].f2;
}
