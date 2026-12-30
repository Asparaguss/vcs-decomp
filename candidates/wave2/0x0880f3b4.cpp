typedef unsigned char Byte;

extern "C" unsigned int mapIconColour(void* self, int index, unsigned char flag) {
    unsigned int idx = index;
    switch (idx) {
    case 0: { unsigned int v; if (flag) { v = 0xff484dffu; goto L0; } v = 0x7f0000ffu; L0: return v; }
    case 1: { unsigned int v; if (flag) { v = 0x5fa06affu; goto L1; } v = 0x007f00ffu; L1: return v; }
    case 2: { unsigned int v; if (flag) { v = 0x484dffffu; goto L2; } v = 0x00007fffu; L2: return v; }
    case 3: { unsigned int v; if (flag) { v = 0xe1e1e1ffu; goto L3; } v = 0x7f7f7fffu; L3: return v; }
    case 4: { unsigned int v; if (flag) { v = 0xffff00ffu; goto L4; } v = 0x7f7f00ffu; L4: return v; }
    case 5: { unsigned int v; if (flag) { v = 0xed82b4ffu; goto L5; } v = 0x6e103cffu; L5: return v; }
    case 6: { unsigned int v; if (flag) { v = 0x1effffffu; goto L6; } v = 0x005858ffu; L6: return v; }
    case 7: return 0x6e103cffu;
    default: return index;
    }
}
