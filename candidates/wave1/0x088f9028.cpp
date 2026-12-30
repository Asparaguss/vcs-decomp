extern char g_39fff8b8[];
extern "C" int f_88f9028(int a0) {
    int c = a0 & 0xff;
    if (c < 127) return *(g_39fff8b8 + 1 + c) & 3;
    return 1;
}
