extern "C" {
extern unsigned b578[8];
extern unsigned char e578[8];
void sub_0880c65e4(unsigned char*, unsigned char);
void func_088ca578(unsigned char* self, unsigned char i)
{
    if (b578[i] && e578[i] == 0) {
        if (self[26268 + i] == 2) {
            e578[i] = 1;
            return;
        } else {
            sub_0880c65e4(self, i);
            return;
        }
    }
}
}
