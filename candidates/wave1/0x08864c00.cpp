extern "C" { extern int gTable[52]; }
extern "C" void f(int value, unsigned char flag){
    unsigned short i = 0;
    bool found = false;
    while (i < 52 && !found) {
        if (gTable[i] == value) found = true;
        else i++;
    }
    if (found) {
        if (flag) gTable[i] = 0;
    } else if (!flag) {
        i = 0;
        while (i < 52 && !found) {
            if (gTable[i] == 0) found = true;
            else i++;
        }
        if (found) gTable[i] = value;
    }
}
