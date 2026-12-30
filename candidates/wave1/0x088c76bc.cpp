extern "C" int sub_2fce18(int);

extern "C" int checkKind_088c76bc(int self, int* p)
{
    if (p[5] == 0x18 || p[5] == 0x4a)
        return 0;
    if (sub_2fce18(p[3]))
        return 1;
    return 0;
}
