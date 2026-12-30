typedef unsigned int U; typedef unsigned char B;
struct Rec { int key; float x; float y; };
extern Rec g_table[6];
extern "C" void leaf_08907020(B* p0, B* p1)
{
    B* a2 = (B*)((U*)p0)[288];
    if (a2 == 0 || ((U*)a2)[213] != 6) return;
    U a3 = ((U*)p0)[340];
    if (a3 == 0x15 && ((short*)p0)[43] == 0x21) {
        ((float*)p1)[2] += 0.11f;
        ((float*)p1)[1] -= 0.3f;
        return;
    }
    B r = (a3 == 0x14 || a3 == 0x5);
    if (r & 0xff) {
        short key = ((short*)a2)[43];
        for (int i = 0; i < 6; i++) {
            if (g_table[i].key == key) {
                ((float*)p1)[1] += g_table[i].x;
                ((float*)p1)[2] += g_table[i].y;
                return;
            }
        }
    }
}
