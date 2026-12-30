extern "C" {
extern char table_0880a214[];
void f_880a214(int unused, int index, int value, int a3, int a4, int a5) {
    int b3 = a3 & 0xff;
    int b4 = a4 & 0xff;
    int b5 = a5 & 0xff;
    int* p = (int*)((char*)table_0880a214 + index * 4);
    p[4] = value;
    p[32] = b3;
    p[60] = b5;
    p[88] = b4;
}
}
