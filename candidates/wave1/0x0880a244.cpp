extern "C" {
extern unsigned char flag_0880a227;
int sub_088182968(int, int);
int f_880a244(int unused, int mode) {
    int m = mode & 0xff;
    if (flag_0880a227) return 0;
    return (signed char)sub_088182968(m, 0xff);
}
}
