extern "C" {
void refreshSlot_088db3c4(unsigned char*, unsigned char);
int readSlot_088c9e24(unsigned char* self, unsigned char i)
{
    if (self[0] && i < 5) {
        refreshSlot_088db3c4(self, i);
        return self[i + 26268];
    }
    return 1;
}
}

extern "C" {
void updateSlots_088ca700(unsigned char* self)
{
    if (self[0]) {
        for (unsigned char i = 0; i < 5; i++)
            refreshSlot_088db3c4(self, i);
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
