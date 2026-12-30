extern "C" void* sub_15c2c8();
extern "C" void* sub_15c424();

extern "C" void* findActive_088c63c0()
{
    void* s = sub_15c2c8();
    void* a = sub_15c424();
    if (s == 0 && a != 0) {
        unsigned* t = *(unsigned**)((char*)a + 2120);
        if (t != 0) {
            if ((unsigned char)(((t[18] & 0xe) == 4)))
                s = t;
        }
    }
    return s;
}
