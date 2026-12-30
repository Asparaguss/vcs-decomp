extern "C" {
int sub_088b62fe8();
void sub_088b63158(int, int);
int initSomething() {
    if (sub_088b62fe8()) return 0;
    sub_088b63158(0, 0x300);
    return 1;
}
}
