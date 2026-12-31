extern "C" {
void sub_0880d73c4(unsigned char*, unsigned char);
int func_088c9e24(unsigned char* self, unsigned char i)
{
    if (self[0] && i < 5) {
        sub_0880d73c4(self, i);
        return self[i + 26268];
    }
    return 1;
}
}
