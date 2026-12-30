extern "C" int sub_354294(char*, int);
extern "C" int f_88fc690(char* a0, int a1) {
    int r = 0;
    if (sub_354294(a0, 0x63)) r = 1;
    if (sub_354294(a0, 0x72)) r |= 2;
    if (sub_354294(a0, 0x6c)) r |= 4;
    if (a1 > 0) r |= 8;
    return r;
}
