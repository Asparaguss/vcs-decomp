extern "C" {
void sub_0880d73c4(unsigned char*, unsigned char);
void func_088ca700(unsigned char* self)
{
    if (self[0]) {
        for (unsigned char i = 0; i < 5; i++)
            sub_0880d73c4(self, i);
        if (self[26309] || self[26310]) {
            self[26319] = 0x40;
        } else if (self[26319] < 127) {
            self[26319] += 5;
            if (self[26319] >= 128)
                self[26319] = 127;
        }
    }
}
}
