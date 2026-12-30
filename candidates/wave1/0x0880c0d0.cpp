extern "C" int sub_354294(char*, int);
extern "C" int sub_354974(char*);
extern "C" void sub_2de0(int, void*, int);

extern "C" int f_880c0d0(int a0, char* a1)
{
    int self = a0;
    char* p = a1;
    char c = *a1;
    if (c == 0)
        return 0;
    if (c == ';')
        p = p + 1;
    int s2 = sub_354294(p, ';');
    if (s2 == 0)
        s2 = (int)p + sub_354974(p);
    sub_2de0(self, p, s2 - (int)p);
    return s2;
}
