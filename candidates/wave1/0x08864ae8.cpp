struct Entry { int f0, f1, f2; };
extern "C" { extern Entry gArray[80]; }
extern "C" void f(int a0, int a1, int a2){
    unsigned short i = 0;
    bool found = false;
    while (i < 80 && !found) {
        if (gArray[i].f0 == a0) found = true;
        else i++;
    }
    if (found) {
        if (a2 == gArray[i].f2) {
            gArray[i].f0 = 0;
            gArray[i].f1 = -1;
            gArray[i].f2 = -1;
        } else {
            gArray[i].f1 = a2;
        }
    } else {
        i = 0;
        while (i < 80 && !found) {
            if (gArray[i].f0 == 0) found = true;
            else i++;
        }
        if (found) {
            gArray[i].f0 = a0;
            gArray[i].f1 = a2;
            gArray[i].f2 = a1;
        }
    }
}
