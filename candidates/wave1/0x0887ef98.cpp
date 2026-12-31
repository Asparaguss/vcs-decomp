extern unsigned int g_arr[3];
extern "C" int fn(void*, void*, int, unsigned int*);
extern unsigned char g_byte;
extern "C" int f_887ef98(void* self) {
    fn(self, (char*)self + 16, 1, g_arr);
    unsigned char r = (g_arr[0] != 0); g_byte = r & 0xff;
    return 0;
}
